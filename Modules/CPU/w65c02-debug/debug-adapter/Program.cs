using System.Net.Sockets;
using W65C02DebugAdapter;

// Two ways this executable can run:
//
//   (production / normal use)   W65C02DebugAdapter.exe
//     VS Code spawns this directly and talks DAP over stdin/stdout, per the
//     "program" entry in the extension's package.json.
//
//   (debugging the adapter itself)   W65C02DebugAdapter.exe --server 4711
//     Instead of stdio, this listens on a TCP port and waits for VS Code to
//     connect to it. Run THIS process directly under the C# debugger (F5 in
//     the debug-adapter project) so your breakpoints in W65C02DebugSession.cs
//     etc. are live from the start, then point a launch.json at it with a
//     "debugServer": 4711 attribute — VS Code will connect over the socket
//     instead of spawning a new copy of the adapter.
//
// IMPORTANT: in stdio mode, stdout IS the DAP transport — never Console.Write
// anything outside DapServer.Write(), or you'll corrupt the protocol stream.
// Console.Error is safe in both modes for diagnostic logging.

var session = new W65C02DebugSession();

if (args.Length >= 2 && args[0] == "--server" && int.TryParse(args[1], out int port))
{
    var listener = new TcpListener(System.Net.IPAddress.Loopback, port);
    listener.Start();
    Console.Error.WriteLine($"W65C02DebugAdapter listening on 127.0.0.1:{port} — waiting for VS Code to connect...");

    using var client = listener.AcceptTcpClient();
    Console.Error.WriteLine("Client connected.");
    var stream = client.GetStream();

    var server = new DapServer(stream, stream, onRequest: session.HandleRequest);
    server.Run();
}
else
{
    var server = new DapServer(
        Console.OpenStandardInput(),
        Console.OpenStandardOutput(),
        onRequest: session.HandleRequest
    );
    server.Run();
}
