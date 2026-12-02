
using System.Runtime.Intrinsics;
using System.Security.Cryptography.X509Certificates;
using ABS_Data_Systems;
using NAudio.Wave;
using System.Linq;

namespace Vintage_Computer_Tester
{
    public partial class Frm_Main : Form
    {
        private Cls_Serial _ABSSerial = new Cls_Serial();
        private string Script_Path = @"D:\ABS_MutipleProcessorComputer\Firmware\Win_Comm_App\Test_Scripts";
        private string Script_FolderName = "Test_Scripts";
        private string Script_Ext = ".script";
        private bool _serialInitialized = false;

        public Frm_Main()
        {
            InitializeComponent();
        }

        private void Frm_Main_Load(object sender, EventArgs e)
        {
            Load_SystemCommPorts();
            Fill_LstScriptsFromDirectory(Script_Path);
            //ConvertAudioFile();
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

        private void Fill_LstScriptsFromDirectory(string dirPath)
        {
            // Clear the list box, just in case we are calling this with a new folder
            lst_Scripts.Items.Clear();

            // Get a list of files from this folder
            var dir = Directory.GetFiles(dirPath);

            // Go thought the list and add the ones with the Script_Ext to the list box
            foreach (var file in dir)
            {
                var filename = Path.GetFileName(file);
                if (filename.Contains(Script_Ext))
                {
                    filename = filename.Replace(Script_Ext, "");
                    lst_Scripts.Items.Add(filename);
                }
            }

            if (lst_Scripts.Items.Count > 0)
            {
                lst_Scripts.SelectedIndex = 0;
            }

        }
        private void btn_Load_Scripts_Click(object sender, EventArgs e)
        {
            // This button is used to fill the list box with the scripts.
            // Our program will be using the file name as the description and the
            // extension will be script. 
            // All scripts, for now, will be stored in the same folder. 
            // When loading the filename, the extension will be deleted from the list box.
            // The filename will be constructed later when loading it.

            // This code, for now, is pretty redundant because I am using a fix location with the 
            // Script_Path. 
            folderBrowserDialog1.SelectedPath = Script_Path;
            folderBrowserDialog1.ShowDialog();

            Fill_LstScriptsFromDirectory(folderBrowserDialog1.SelectedPath);
        }

        private string MakeFileNameFromListBox()
        {
            var results = Script_Path + @"\" + lst_Scripts.SelectedItem.ToString() + Script_Ext;
            return results;
        }
        private void btn_Execute_Script_Click(object sender, EventArgs e)
        {
            lst_Status.Items.Clear();
            ResetbtnContunue();

            // Open the communication port
            if (!_serialInitialized)
            {
                _ABSSerial.Initialize(cbo_Ports.Text);
                _serialInitialized = true;
            }
            var cmdList = File.ReadAllText(MakeFileNameFromListBox()).Split(Environment.NewLine);

            ScriptProcessor.ProcessScript(cmdList, lst_Status, ref _ABSSerial, chk_SingleStep.Checked, btnContinue);
        }
        private void ResetbtnContunue()
        {
            btnContinue.Text = "Continue";
        }
        private void btnContinue_Click(object sender, EventArgs e)
        {
            ResetbtnContunue();
        }
    }
}
