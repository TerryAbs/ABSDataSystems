using System.Text;
using System.Text.Json;
using System.Text.Json.Nodes;

namespace W65C02DebugAdapter;

/// <summary>
/// Handles the wire format of the Debug Adapter Protocol: messages are JSON,
/// each prefixed with an HTTP-style "Content-Length: N\r\n\r\n" header, sent
/// over stdin/stdout. This class knows nothing about the W65C02 — it just
/// reads requests, hands them to a dispatch callback, and writes back
/// responses/events. Deliberately dependency-free (System.Text.Json only).
/// </summary>
public sealed class DapServer
{
    private readonly Stream _input;
    private readonly Stream _output;
    private readonly object _writeLock = new();
    private int _seq = 0;

    public delegate void RequestHandler(DapServer server, string command, int requestSeq, JsonNode? args);
    private readonly RequestHandler _onRequest;

    public DapServer(Stream input, Stream output, RequestHandler onRequest)
    {
        _input = input;
        _output = output;
        _onRequest = onRequest;
    }

    /// <summary>Blocking read loop. Call this from Main() after wiring up the session.</summary>
    public void Run()
    {
        while (true)
        {
            var json = ReadMessage();
            if (json is null) return; // stdin closed -> VS Code tore down the session

            var node = JsonNode.Parse(json);
            var type = node?["type"]?.GetValue<string>();
            if (type != "request") continue; // adapters only receive "request" messages

            var command = node!["command"]!.GetValue<string>();
            var requestSeq = node["seq"]!.GetValue<int>();
            var args = node["arguments"];

            try
            {
                _onRequest(this, command, requestSeq, args);
            }
            catch (Exception ex)
            {
                SendErrorResponse(requestSeq, command, ex.Message);
            }
        }
    }

    private string? ReadMessage()
    {
        int contentLength = -1;
        string? line;
        while ((line = ReadHeaderLine()) != string.Empty)
        {
            if (line is null) return null;
            if (line.StartsWith("Content-Length:", StringComparison.OrdinalIgnoreCase))
            {
                if (!int.TryParse(line["Content-Length:".Length..].Trim(), out contentLength) ||
                    contentLength < 0 || contentLength > 1048576)
                    throw new IOException("Invalid DAP Content-Length");
            }
        }
        if (contentLength < 0) return null;

        var buffer = new byte[contentLength];
        int read = 0;
        while (read < contentLength)
        {
            int n = _input.Read(buffer, read, contentLength - read);
            if (n <= 0) return null;
            read += n;
        }
        return Encoding.UTF8.GetString(buffer);
    }

    private string? ReadHeaderLine()
    {
        var sb = new StringBuilder();
        int b;
        while ((b = _input.ReadByte()) != -1)
        {
            if (b == '\r') continue;
            if (b == '\n') return sb.ToString();
            sb.Append((char)b);
        }
        return sb.Length == 0 ? null : sb.ToString();
    }

    public void SendResponse(int requestSeq, string command, object? body = null, bool success = true, string? message = null)
    {
        var msg = new JsonObject
        {
            ["type"] = "response",
            ["request_seq"] = requestSeq,
            ["success"] = success,
            ["command"] = command,
        };
        if (message is not null) msg["message"] = message;
        if (body is not null) msg["body"] = JsonSerializer.SerializeToNode(body);
        Write(msg);
    }

    public void SendErrorResponse(int requestSeq, string command, string message)
        => SendResponse(requestSeq, command, success: false, message: message);

    /// <summary>Send an unsolicited event, e.g. "stopped", "output", "terminated".</summary>
    public void SendEvent(string eventName, object? body = null)
    {
        var msg = new JsonObject
        {
            ["type"] = "event",
            ["event"] = eventName,
        };
        if (body is not null) msg["body"] = JsonSerializer.SerializeToNode(body);
        Write(msg);
    }

    private void Write(JsonNode msg)
    {
        lock (_writeLock)
        {
            msg["seq"] = ++_seq;
            var bytes = Encoding.UTF8.GetBytes(msg.ToJsonString());
            var header = Encoding.ASCII.GetBytes($"Content-Length: {bytes.Length}\r\n\r\n");
            _output.Write(header, 0, header.Length);
            _output.Write(bytes, 0, bytes.Length);
            _output.Flush();
        }
    }
}
