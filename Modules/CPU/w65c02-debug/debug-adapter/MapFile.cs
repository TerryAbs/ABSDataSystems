using System.Text.RegularExpressions;

namespace W65C02DebugAdapter;

public sealed record MapSymbol(string Name, int Address, string Section);

/// <summary>
/// Parses the WDC linker's ".map" file — section boundaries plus every
/// global function/variable name and its absolute address. symbols.dbg
/// gives address<->line; this gives address<->name, which is what turns a
/// stack frame from "PC=$85A0" into "_Generic_StateMachineByPtr+0x100" and
/// lets a "Globals" scope show your actual driver/IRQ state by name.
///
/// Shape:
///   "Section CODE:"
///     "  00008688 _Initialize_Driver"
///     ...
///   (blank line ends the section)
/// </summary>
public sealed class MapFile
{
    // "Section CODE:" headers, plus the "ABSOLUTES:" block (e.g. _START, IRQ).
    private static readonly Regex SectionHeader = new(@"^(?:Section\s+(?<name>\S+)|(?<name>ABSOLUTES)):\s*$", RegexOptions.Compiled);
    private static readonly HashSet<string> DataSections = new() { "DATA", "UDATA", "KDATA", "PAGE0" };
    private static readonly Regex SymbolLine = new(@"^\s*(?<addr>[0-9A-Fa-f]{8})\s+(?<name>\S+)\s*$", RegexOptions.Compiled);

    // Sorted ascending by address so we can binary/linear-search "nearest preceding symbol".
    private readonly List<MapSymbol> _symbols = new();
    public IReadOnlyDictionary<string, (int Start, int End)> Sections { get; }

    private MapFile(List<MapSymbol> symbols, Dictionary<string, (int, int)> sections)
    {
        _symbols = symbols.OrderBy(s => s.Address).ToList();
        Sections = sections;
    }

    public static MapFile Load(string mapPath)
    {
        var symbols = new List<MapSymbol>();
        var sections = new Dictionary<string, (int, int)>();
        string? currentSection = null;
        var sectionAddrs = new List<int>();

        void FlushSection()
        {
            if (currentSection is not null && sectionAddrs.Count > 0)
                sections[currentSection] = (sectionAddrs.Min(), sectionAddrs.Max());
        }

        foreach (var raw in File.ReadLines(mapPath))
        {
            var sm = SectionHeader.Match(raw);
            if (sm.Success)
            {
                FlushSection();
                currentSection = sm.Groups["name"].Value;
                sectionAddrs = new List<int>();
                continue;
            }

            if (raw.Trim().Length == 0) { FlushSection(); currentSection = null; continue; }

            var ym = SymbolLine.Match(raw);
            if (ym.Success && currentSection is not null)
            {
                int addr = Convert.ToInt32(ym.Groups["addr"].Value, 16);
                string name = ym.Groups["name"].Value;
                symbols.Add(new MapSymbol(name, addr, currentSection));
                sectionAddrs.Add(addr);
            }
        }
        FlushSection();

        return new MapFile(symbols, sections);
    }

    /// <summary>All named globals (variables) in DATA/UDATA/KDATA — used to populate a "Globals" scope.</summary>
    public IEnumerable<MapSymbol> DataSymbols =>
        _symbols.Where(s => s.Section is "DATA" or "UDATA" or "KDATA"
                          && !s.Name.StartsWith("_BEG_") && !s.Name.StartsWith("_END_"));

    /// <summary>
    /// Nearest preceding named code symbol for a PC value, plus the byte
    /// offset into it — e.g. ("_Generic_StateMachineByPtr", 0x100). Searches
    /// every non-data section (CODE, startup, nmi_code, ABSOLUTES such as
    /// _START), skips the synthetic _BEG_/_END_ markers, and rejects a match
    /// whose section ends (_END_ marker) at or before the address.
    /// </summary>
    public (string Name, int Offset)? FunctionForAddress(int address)
    {
        MapSymbol? best = null;
        foreach (var s in _symbols)
        {
            if (s.Address > address) break; // list is sorted ascending
            if (DataSections.Contains(s.Section)) continue;
            if (s.Name.StartsWith("_BEG_") || s.Name.StartsWith("_END_")) continue;
            best = s;
        }
        if (best is null) return null;
        var end = _symbols.FirstOrDefault(s => s.Section == best.Section && s.Name.StartsWith("_END_"));
        if (end is not null && address >= end.Address) return null;
        return (best.Name, address - best.Address);
    }
}
