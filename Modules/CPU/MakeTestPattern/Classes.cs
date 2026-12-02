using System;
using System;
using System.CodeDom.Compiler;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Reflection;
using System.Runtime.Intrinsics.Arm;
using System.Text;
using System.Threading.Tasks;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace MakeTestPattern
{
    public class TestTable
    {
        // Properties corresponding to the parameters used in CreateTestPoint
        public int TestNumber { get; set; }
        public string AddressData { get; set; }
        public int Address { get; set; }
        public string? A15 { get; set; }
        public string? A14_A11 { get; set; }
        public string? A10_A7 { get; set; }
        public string? A6 { get; set; }
        public string? A5 { get; set; }
        public string? A4 { get; set; }
        public string? A3 { get; set; }
        public string? A2 { get; set; }
        public string? A1 { get; set; }
        public string? A0 { get; set; }
        public string? JLNK { get; set; }
        public string? RWB { get; set; }
        public string? PGMMODE { get; set; }
        public string? RDY { get; set; }
        public string? PGRCS { get; set; }
        public string? INTCS { get; set; }
        public string? PSCCS { get; set; }
        public string? ROMCE { get; set; }
        public string? ROMOE { get; set; }
        public string? RAMCE { get; set; }
        public string? RAMOE { get; set; }
        public string? BE { get; set; }
        public string? PD3 { get; set; }
        public string? PD2 { get; set; }
        public string? PD1 { get; set; }
        public string? PD0 { get; set; }


        // Constructor
        public TestTable() { }
        public string HighLow(char v)
        {
            var results = "L";
            if (v == '1')
            {
                results = "H";
            }
            return results;
        }
        public string DecodeAddressAND(int address, int index_0, int index_1, int index_2, int index_3)
        {
            var results = "H";
            var add = DecodeAddress(address, index_0);
            add+=DecodeAddress(address, index_1);
            add += DecodeAddress(address, index_2);
            add += DecodeAddress(address, index_3);
            if (add == "HHHH")
            {
                results = "L";
            }
            return results;
        }
        public string DecodeAddress(int address, int index)
        {
            var bits = Convert.ToString(address, 2).PadLeft(16, '0').ToCharArray();
            return HighLow(bits[index]);
        }
        // Method to create a test point in the test table
        public TestTable CreateTestPoint(int testNumber, string address, string jlinkMode, string pgmmode, string rwb, 
                                            string rdy, string pgrcs, string intcs, string psccs,
                                            string romce, string romoe, string ramce, string ramoe,
                                            string be)
        {
            TestNumber= testNumber;
            AddressData = address;
            Address = int.Parse(address, System.Globalization.NumberStyles.HexNumber);
            RWB = rwb;
            PGMMODE = pgmmode;
            JLNK = jlinkMode;
            A15 = DecodeAddress(Address, 0);
            A14_A11 = DecodeAddressAND(Address, 1, 2, 3, 4);
            A10_A7 = DecodeAddressAND(Address, 5, 6, 7, 8);

            A6 = DecodeAddress(Address, 9);
            A5 = DecodeAddress(Address, 10);
            A4 = DecodeAddress(Address, 11);

            A3 = DecodeAddress(Address, 12);
            A2 = DecodeAddress(Address, 13);
            A1 = DecodeAddress(Address, 14);
            A0 = DecodeAddress(Address, 15);

            PD3 = DecodeAddress(Address, 12);
            PD2 = DecodeAddress(Address, 13);
            PD1 = DecodeAddress(Address, 14);
            PD0 = DecodeAddress(Address, 15);

            RDY = rdy;
            PGRCS = pgrcs;
            INTCS = intcs;
            PSCCS = psccs;
            ROMCE = romce;
            ROMOE = romoe;
            RAMCE = ramce;
            RAMOE = ramoe;
            BE = be;
            return this;
        }
    }
}