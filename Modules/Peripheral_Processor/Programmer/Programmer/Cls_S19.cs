using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Programmer
{
    public class Cls_S19
    {
        public string? Line { get; set; }
        public string? Type { get; set; }
        public byte[]? CRCCheckData { get; set; }
        public string? ByteCount { get; set; }
        public string? Address { get; set; }
        public List<string>? Data { get; set; }
        public string? CheckSum { get; set; }
        public bool Valid{ get; set; }
    }
}
