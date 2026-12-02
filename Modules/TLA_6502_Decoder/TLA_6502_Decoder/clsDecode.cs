using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace TLA_6502_Decoder
{
    
    //Sample, RAM_nCE, RAM_nOE, ROM_nCE, ROM_nOE, RWB, Sync, Data, Address  
    public class clsDecode
    {
        public string Sample { get; set; }
        public string RAM_nCE { get; set; }
        public string RAM_nOE { get; set; }
        public string ROM_nCE { get; set; }
        public string ROM_nOE { get; set; }
        public string RWB { get; set; }
        public string Sync { get; set; }
        public string Address{ get; set; }
        public string Data{ get; set; }
        public string Assembler { get; set; }
        public string Page{ get; set; }

    }
}
