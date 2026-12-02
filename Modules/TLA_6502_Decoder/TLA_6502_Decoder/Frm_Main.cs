using static System.Windows.Forms.VisualStyles.VisualStyleElement.Tab;
using System;
using System.Data;
using System.IO;
using System.Text;
using System.Diagnostics;
using System.ComponentModel.DataAnnotations;
using System.Reflection.Emit;
using System.Runtime.CompilerServices;
using NAudio.Utils;

namespace TLA_6502_Decoder
{
    public partial class Frm_Main : Form
    {
        private string _filePath = @"D:\ABS_MutipleProcessorComputer\Firmware\TLA_6502_Decoder\6502_Listings\";
        private string _filename = "RealCode.txt";
        private string _Outfilename = "RealCode.lst";
        private string _fullFilename = "";
        private string _OutFullFilename = "";
        private bool StartFlag = false;
        private bool RebootFlag = false;

        private List<clsDecode> _sourceCode = new List<clsDecode>();
        public Frm_Main()
        {
            InitializeComponent();
        }

        private void Frm_Main_Load(object sender, EventArgs e)
        {
            _fullFilename = _filePath + _filename;
            _OutFullFilename = _filePath + _Outfilename;
        }
        private clsDecode DecodeLine(string line)
        {
            //Sample, RAM_nCE, RAM_nOE, ROM_nCE, ROM_nOE, RWB, Sync, Data, Address  
            var results = new clsDecode();
            var data = line.Split(new char[] { '\t', });

            results.Sample = data[0].ToString().Trim();
            results.RAM_nCE = data[1].ToString().Trim();
            results.RAM_nOE = data[2].ToString().Trim();
            results.ROM_nCE = data[3].ToString().Trim();
            results.ROM_nOE = data[4].ToString().Trim();
            results.RWB = data[5].ToString().Trim();
            results.Sync = data[6].ToString().Trim();
            results.Data = "0x" + data[7].ToString().Trim();
            results.Address = "0x" + data[8].ToString().Trim();
            // Add Page values
            var page = Convert.ToInt32(data[8].ToString().Trim(), 16);
            results.Assembler = "";
            results.Page = (page / 256).ToString();
            return results;
        }

        private void DecodeData(ref clsDecode data)
        {
            // Determine status
            if (data.Sync == "1")            // Opcode
            {
                data.Assembler = "OpCode = " + data.Data;
            }
            else
            {
                if (data.RWB == "1")
                {
                    if (data.ROM_nCE == "0")
                    {
                        // Reading ROM
                        data.Assembler = "Read ROM";
                        if (data.ROM_nOE == "1")
                        {
                            data.Assembler = "Read ROM - Bad State";
                        }
                    }
                    if (data.RAM_nCE == "0")
                    {
                        data.Assembler = "Read RAM";
                        // Reading RAM
                        if (data.RAM_nOE == "1")
                        {
                            data.Assembler = "Read RAM - Bad State";
                        }
                    }
                }
                else
                {
                    if (data.ROM_nCE == "0")
                    {
                        data.Assembler = "Write ROM";
                        // Reading ROM
                        if (data.ROM_nOE == "0")
                        {
                            data.Assembler = "Write ROM - Bad State";
                        }
                    }
                    if (data.RAM_nCE == "0")
                    {
                        // Reading RAM
                        data.Assembler = "Read RAM";
                        if (data.RAM_nOE == "0")
                        {
                            data.Assembler = "Write RAM Bad State";
                        }
                    }
                }
            }
        }
        private void Btn_Decode_Click(object sender, EventArgs e)
        {
            var fileStream = new FileStream(_fullFilename, FileMode.Open, FileAccess.Read);
            using (var streamReader = new StreamReader(fileStream, Encoding.UTF8))
            {
                string line;
                var lcount = 0;
                var dcodecount = 0;
                while ((line = streamReader.ReadLine()) != null)
                {
                    // Skip first line as it contains the HEader
                    if (lcount > 1)
                    {
                        var Thisline = DecodeLine(line);
                        if (Thisline.Address == "0xFFFC")
                        {
                            if (StartFlag)
                            {
                                RebootFlag = true;
                                break;
                            }

                            StartFlag = true;
                        }
                        if (StartFlag)
                        {
                            _sourceCode.Add(Thisline);
                            dcodecount++;
                        }
                    }

                    lcount++;
                }
            }

            if (File.Exists(_OutFullFilename))
            {
                File.Delete(_OutFullFilename);
            }
            var fsW = new FileStream(_OutFullFilename, FileMode.Create, FileAccess.Write);
            var streamwriter = new StreamWriter(fsW);

            foreach (var line in _sourceCode)
            {
                var msg = String.Format("{0}\t{1}\t//{2}", line.Address, line.Data, line.Assembler);
                streamwriter.WriteLine(msg);
            }
            streamwriter.Flush();
            streamwriter.Close();
            fileStream.Close();
            Close();
        }
    }
}

