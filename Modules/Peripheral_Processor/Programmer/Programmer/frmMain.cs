using System.Diagnostics;
using System.Diagnostics.Metrics;
using ABS_Data_Systems;
using static System.Windows.Forms.LinkLabel;

namespace Programmer
{
    public partial class frmMain : Form
    {
        private delegate void SafeCallDelegateInt(int amount);
        private List<Cls_S19>? S19Data;
        private List<Programming>? Pgm;
        private Cls_Serial _ABSSerial = new Cls_Serial();
        private bool _serialInitialized = false;
        private string _FileName = "";
        private const string _C_FileName = @"D:\ABS_MutipleProcessorComputer\Firmware\CPU\CPU_Board_BIOS_VS\build\CPU_Board_BIOS.S19";
        private const string _O_FileName = @"D:\ABS_MutipleProcessorComputer\Firmware\CPU\CPU_Board_BIOS_VS\build\ROMDump.txt";
        public frmMain()
        {
            InitializeComponent();
        }

        private void frmMain_Load(object sender, EventArgs e)
        {
            //#if DEBUG
            //            this.Left = 300;
            //            this.Top = 300;
            //#endif
            Load_SystemCommPorts();
        }
        public static byte[] StringToByteArray(string hex)
        {
            return Enumerable.Range(0, hex.Length)
                             .Where(x => x % 2 == 0)
                             .Select(x => Convert.ToByte(hex.Substring(x, 2), 16))
                             .ToArray();
        }
        public static string WriteToDevice(ref ABS_Data_Systems.Cls_Serial ABSSerial, string cmd)
        {
            ABSSerial.Write(cmd.ToString());

            string response = "";
            while (true)
            {
                if (response.IndexOf(Environment.NewLine) > 0)
                {
                    response = response.Replace(Environment.NewLine, "");
                    break;
                }

                while (ABSSerial.Data_Available())
                {
                    Application.DoEvents();
                    response += ABSSerial.Read_Line();
                }
                Application.DoEvents();
            }
            return response;
        }
        public static string ReadFromDevice(ref ABS_Data_Systems.Cls_Serial ABSSerial)
        {
            string response = "";
            while (true)
            {
                if (response.IndexOf(Environment.NewLine) > 0)
                {
                    response = response.Replace(Environment.NewLine, "");
                    break;
                }

                while (ABSSerial.Data_Available())
                {
                    Application.DoEvents();
                    response += ABSSerial.Read_Line();
                }
                Application.DoEvents();
            }
            return response;
        }
        private void LoadS19File(string filename)
        {
            if (!File.Exists(filename))
            {
                lb_Status.Text = @"File not found";
                return;
            }
            S19Data = new List<Cls_S19>();

            var cmdList = File.ReadAllText(filename).Split('\n');
            foreach (var cmd in cmdList)
            {
                var item = new Cls_S19();
                var Linestr = cmd.Replace("\r", "");
                if (Linestr.Length > 2)
                {
                    item.Line = Linestr;
                    item.Type = Linestr.Substring(0, 2);
                    if (item.Type == "S1")
                    {
                        item.ByteCount = Linestr.Substring(2, 2);
                        item.Address = Linestr.Substring(4, 4);
                        item.CRCCheckData = StringToByteArray(Linestr.Substring(2, Linestr.Length - 4));
                        item.Data = new List<String>();
                        var skipHeader = 0;
                        foreach (var CRCItem in item.CRCCheckData)
                        {
                            // Start at the data. Skip over the Byte Counter and address data
                            if (skipHeader > 2)
                            {
                                var value = CRCItem.ToString("X1");
                                item.Data.Add(value);
                            }
                            skipHeader++;
                        }

                        item.CheckSum = Linestr.Substring(Linestr.Length - 2, 2);
                        var crc = 0;

                        foreach (var dataitem in item.CRCCheckData)
                        {
                            crc += dataitem;
                        }
                        item.Valid = false;
                        var crcStr = crc.ToString("X8");
                        var testCrc = Convert.ToByte(crcStr.Substring(crcStr.Length - 2, 2), 16);
                        if ((255 - testCrc) == Convert.ToByte(item.CheckSum, 16))
                        {
                            item.Valid = true;
                        }

                        // Not sure how to fix this issues with the compile. 
                        // What is happening is that data values meant for Ram are being placed in the S19 file.
                        // Therefore this is causing an issue. What needs to happen is that we fix the compiler.
                        // Assuming I cannot, All Ram address will be ignored.
                        var ad = int.Parse(item.Address, System.Globalization.NumberStyles.HexNumber);
                        if (ad >= int.Parse("8000", System.Globalization.NumberStyles.HexNumber))
                        {
                            S19Data.Add(item);
                        }
                    }
                }
            }
            // Now create the Data we plan on sending to the programming.

            Pgm = new List<Programming>();
            foreach (var item in S19Data)
            {
                var d = new Programming
                {
                    Page = "00",
                    Address = PadString(str: item.Address, 4)
                };
                var data = "";
#pragma warning disable CS8602 // Dereference of a possibly null reference.
                foreach (var dataitem in item.Data)
                {
                    if (data.Length > 0)
                    {
                        data += " ";
                    }
                    data += PadString(dataitem, 2) + " ";
                }
                d.Data = data;
                Pgm.Add(d);
            }
        }
        private string PadString(string str, int len)
        {
            var results = str;
            while (results.Length < len)
            {
                results = "0" + results;
            }
            return results;
        }

        private void UpdateProgressBar(int amount)
        {
            if (amount > 100)
            {
                amount = 100;
            }

            if (progressBar1.InvokeRequired)
            {
                var d = new SafeCallDelegateInt(UpdateProgressBar);

                progressBar1.Invoke(d, new object[] { amount });
            }
            else
            {
                progressBar1.Value = amount;
                Application.DoEvents();
            }
        }

        private void btn_Program_Click(object sender, EventArgs e)
        {
            _FileName = _C_FileName;


            LoadS19File(_FileName);

            if (!_serialInitialized)
            {
                _ABSSerial.Initialize(cbo_Ports.Text);
                _serialInitialized = true;
            }

            lb_Status.Text = @"Erasing Part";
            if (WriteToDevice(ref _ABSSerial, "ERASEPART") != "OK")
            {
                lb_Status.Text = @"Failed";
                return;
            }
            var counter = Pgm.Count;
            var lines = 0;
            foreach (var item in Pgm)
            {
                lb_Page.Text = item.Page;
                lb_Address.Text = item.Address;
                lines++;

                var cmd = string.Format("WRITEBUFFER {0} {1} ", item.Page, item.Address);
#pragma warning disable CS8602 // Dereference of a possibly null reference.
#pragma warning restore CS8602 // Dereference of a possibly null reference.
                lb_Data.Text = item.Data;
                cmd += item.Data;
                var response = WriteToDevice(ref _ABSSerial, cmd);
                if (response.IndexOf("OK") < 0)
                {
                    lb_Status.Text = @"Failed";
                    return;
                }
                UpdateProgressBar(Convert.ToInt32(Convert.ToDouble(lines) / Convert.ToDouble(counter) * 100.0));
            }
            Close();
        }
        private void Load_SystemCommPorts()
        {
            // Use the ABS Serial Port Library; Get a list of active Serial Ports.
            var comlist = _ABSSerial.GetListofCommDevices();
            // Fill the combo box with the values
            foreach (var com in comlist)
            {
                cbo_Ports.Items.Add(com);
            }
            // If there is data in the list; then select the first one for now.
            // In our test computer, there will only be one.
            // Later on, we might want to save the currently select port.
            if (cbo_Ports.Items.Count > 0)
            {
                cbo_Ports.SelectedIndex = 0;
            }
        }
        private void btn_Exit_Click(object sender, EventArgs e)
        {
            Close();
        }

        private void btn_Read_Click(object sender, EventArgs e)
        {
            var buffer = "";
            if (!_serialInitialized)
            {
                _ABSSerial.Initialize(cbo_Ports.Text);
                _serialInitialized = true;
            }
            // Once the programmer enters into the programming mode.
            // The address space is automatically
            // adjusted to control A0-A14 to read/Write from the ROM Hardware

            var address = 32768;        // Represents physically location of the hardware has the PrmMode handles A15 control
                                        // Therefor Address of 0 is really 8000 and Address 7FE0 is really FFE0
            var addressStrTmp = "";
            var header = 0;
            while (address < 65535)
            {
                // Page, Address, Size in Bytes
                addressStrTmp = Convert.ToString(address, 16).ToUpper();
                // These arguments appear to be in Hex.
                var cmd = string.Format("READMEMORY {0} {1}", addressStrTmp, 16); // 10 Hex = 16 bytes
                var tmpbuffer = WriteToDevice(ref _ABSSerial, cmd);
                var indexofOK = tmpbuffer.IndexOf("OK");
                if (indexofOK < 0)
                {
                    lb_Status.Text = @"Failed";
                    return;
                }
                var tmpstr = tmpbuffer.Substring(0, indexofOK);

                // CPU's version of the Addressing. with A15 Sent
                var addressStr = Convert.ToString(address, 16).ToUpper();

                lb_Address.Text = addressStr;
                if (header == 0)
                {
                    buffer += Environment.NewLine + "     00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F" + Environment.NewLine;
                }
                buffer += addressStr + " " + tmpstr + Environment.NewLine;
                address += 16;                          // We are working in int and converting to hex, so 16 is needed here

                header++;
                if (header == 16)
                {
                    header = 0;
                }
            }
            // Save Buffer

            var FullFilename = _O_FileName;

            if (File.Exists(FullFilename))
            {
                File.Delete(FullFilename);
            }
            var fsW = new FileStream(FullFilename, FileMode.Create, FileAccess.Write);
            new StreamWriter(fsW).WriteLine(buffer);
            new StreamWriter(fsW).Flush();
            new StreamWriter(fsW).Close();
            fsW.Close();
            Close();
        }
    }
}