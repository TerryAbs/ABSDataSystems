using System.Text.RegularExpressions;

namespace W65C02DebugAdapter;

public sealed record LineRecord(int FileIndex, int SourceLine, int Address, int Length);

/// <summary>
/// Parses the WDC Tools linker debug format (the "symbols.dbg" your CMake/ninja
/// build already produces — this is a real linker debug file, not a listing).
///
/// Relevant shape:
///   "N file entries"
///     "  0: nlines=172 <D:/.../CommDriver.c>"
///     ...
///   "module 0: D:/.../CommDriver.obj"
///     "  file 0 line 15 @ 8000 ps=30 len=7"
///     ...
///
/// We only need the file table and the "file F line L @ ADDR len=N" records —
/// symbol/aux entries are ignored since DAP breakpoints/stepping only need
/// address<->source-line, not type info.
/// </summary>
public sealed class SymbolTable
{
    private static readonly Regex FileEntry = new(
        @"^\s*(?<idx>\d+):\s+nlines=(?<nlines>\d+)\s+<(?<path>.+)>\s*$",
        RegexOptions.Compiled);

    private static readonly Regex LineRecordPattern = new(
        @"^\s*file\s+(?<file>-?\d+)\s+line\s+(?<line>\d+)\s+@\s+(?<addr>[0-9A-Fa-f]+)\s+ps=\S+\s+len=(?<len>\d+)\s*$",
        RegexOptions.Compiled);

    private readonly Dictionary<int, string> _files = new();
    private readonly List<LineRecord> _lines = new();

    public static SymbolTable Load(string dbgPath)
    {
        var table = new SymbolTable();
        foreach (var raw in File.ReadLines(dbgPath))
        {
            var fm = FileEntry.Match(raw);
            if (fm.Success)
            {
                int idx = int.Parse(fm.Groups["idx"].Value);
                table._files[idx] = fm.Groups["path"].Value.Trim();
                continue;
            }

            var lm = LineRecordPattern.Match(raw);
            if (lm.Success)
            {
                int file = int.Parse(lm.Groups["file"].Value);
                int line = int.Parse(lm.Groups["line"].Value);
                int addr = Convert.ToInt32(lm.Groups["addr"].Value, 16);
                int len = int.Parse(lm.Groups["len"].Value);
                table._lines.Add(new LineRecord(file, line, addr, len));
            }
        }
        return table;
    }

    /// <summary>All source files this debug info knows about, keyed by the file index used in breakpoints/stack frames.</summary>
    public IReadOnlyDictionary<int, string> Files => _files;

    /// <summary>
    /// Match a path VS Code hands us in a setBreakpoints/source request against
    /// the debug file table. Normalizes slashes and compares case-insensitively,
    /// falling back to a filename-only match since drive-letter casing and
    /// relative-vs-absolute paths can differ between VS Code and the build.
    /// </summary>
    public int? FileIndexForPath(string vsCodePath)
    {
        string Normalize(string p) => p.Replace('\\', '/').ToLowerInvariant();
        var target = Normalize(vsCodePath);

        foreach (var (idx, path) in _files)
            if (Normalize(path) == target) return idx;

        var targetName = Path.GetFileName(target);
        foreach (var (idx, path) in _files)
            if (Path.GetFileName(Normalize(path)) == targetName) return idx;

        return null;
    }

    /// <summary>Address of the first instruction generated for this file+line, if any code was emitted there.</summary>
    public int? AddressForLine(int fileIndex, int sourceLine)
    {
        var match = _lines.FirstOrDefault(r => r.FileIndex == fileIndex && r.SourceLine == sourceLine);
        return match is null ? null : match.Address;
    }

    /// <summary>Given a live PC, find which file/line it belongs to — library routines (FileIndex == -1) return null.</summary>
    public (int FileIndex, int SourceLine)? SourceForAddress(int address)
    {
        var exact = _lines.FirstOrDefault(r => address >= r.Address && address < r.Address + r.Length);
        var hit = exact ?? _lines.Where(r => r.Address <= address)
                                  .OrderByDescending(r => r.Address)
                                  .FirstOrDefault();
        if (hit is null || hit.FileIndex < 0) return null;
        return (hit.FileIndex, hit.SourceLine);
    }
}
