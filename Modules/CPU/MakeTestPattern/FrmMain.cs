using System;
using System.Net;
using System.Runtime.Intrinsics.Arm;
using System.Text;
using Microsoft.Win32;
using static System.Windows.Forms.VisualStyles.VisualStyleElement;

namespace MakeTestPattern
{
    public partial class FrmMain : Form
    {
        private enum DATAGRID
        {
            DATAGRID_A15,
            DATAGRID_A14_A11,
            DATAGRID_A10_A7,
            DATAGRID_A6,
            DATAGRID_A5,
            DATAGRID_A4,
            DATAGRID_A3,
            DATAGRID_A2,
            DATAGRID_A1,
            DATAGRID_A0,
            DATAGRID_RBW,
            DATAGRID_RDY,
            DATAGRID_PGM_MODE,
            DATAGRID_JLINK,
            DATAGRID_PGR_CS,
            DATAGRID_INT_CNTRL_CS,
            DATAGRID_PSC_CNTR_CS,
            DATAGRID_ROM_NCE,
            DATAGRID_ROM_NOE,
            DATAGRID_RAM_NCE,
            DATAGRID_RAM_NOE,
            DATAGRID_BE,
            DATAGRID_PCS_D3,
            DATAGRID_PCS_D2,
            DATAGRID_PCS_D1,
            DATAGRID_PCS_D0
        };
        private string _filePath = @"D:\ABS_MutipleProcessorComputer\Firmware\CPU\ATF1502_V2\";
        private string _filename = "ATF1502_PLCC_V2.si";
        private List<string> outputdata = [];
        private List<TestTable> testtable = [];
        private List<DATAGRID> simgrid = [];
        private readonly string RDY_H = "H";
        private readonly string RDY_L = "L";
        private readonly string PRGCS_H = "H";
        private readonly string PRGCS_L = "L";
        private readonly string IntCS_H = "H";
        private readonly string IntCS_L = "L";
        private readonly string PSCCS_H = "H";
        private readonly string PSCCS_L = "L";
        private readonly string ROMCS_H = "H";
        private readonly string ROMCS_L = "L";
        private readonly string ROMCS_Z = "Z";
        private readonly string ROMOE_H = "H";
        private readonly string ROMOE_L = "L";
        private readonly string ROMOE_Z = "Z";
        private readonly string RAMCS_H = "H";
        private readonly string RAMCS_L = "L";
        private readonly string RAMOE_H = "H";
        private readonly string RAMOE_L = "L";
        private readonly string BE_H = "H";
        private readonly string BE_L = "L";
        private readonly string WRITEMODE = "L";
        private readonly string READMODE = "H";
        private readonly string PGMMODE = "L";
        private readonly string RUNMODE = "H";
        private readonly string JLNKMODE_ON = "L";
        private readonly string JLNKMODE_OFF = "H";

        public List<string> Outputdata { get => outputdata; set => outputdata = value; }

        public FrmMain()
        {
            InitializeComponent();
            LoadSimGrid();
        }

        private void LoadSimGrid()
        {
            simgrid.Add(DATAGRID.DATAGRID_A15);
            simgrid.Add(DATAGRID.DATAGRID_A14_A11);
            simgrid.Add(DATAGRID.DATAGRID_A10_A7);
            simgrid.Add(DATAGRID.DATAGRID_A6);
            simgrid.Add(DATAGRID.DATAGRID_A5);
            simgrid.Add(DATAGRID.DATAGRID_A4);
            simgrid.Add(DATAGRID.DATAGRID_A3);
            simgrid.Add(DATAGRID.DATAGRID_A2);
            simgrid.Add(DATAGRID.DATAGRID_A1);
            simgrid.Add(DATAGRID.DATAGRID_A0);
            simgrid.Add(DATAGRID.DATAGRID_RBW);
            simgrid.Add(DATAGRID.DATAGRID_PGM_MODE);
            simgrid.Add(DATAGRID.DATAGRID_JLINK);
            simgrid.Add(DATAGRID.DATAGRID_ROM_NCE);
            simgrid.Add(DATAGRID.DATAGRID_ROM_NOE);
            simgrid.Add(DATAGRID.DATAGRID_RAM_NCE);
            simgrid.Add(DATAGRID.DATAGRID_RAM_NOE);
            simgrid.Add(DATAGRID.DATAGRID_RDY);
            simgrid.Add(DATAGRID.DATAGRID_PGR_CS);
            simgrid.Add(DATAGRID.DATAGRID_INT_CNTRL_CS);
            simgrid.Add(DATAGRID.DATAGRID_PSC_CNTR_CS);
            simgrid.Add(DATAGRID.DATAGRID_BE);
            simgrid.Add(DATAGRID.DATAGRID_PCS_D3);
            simgrid.Add(DATAGRID.DATAGRID_PCS_D2);
            simgrid.Add(DATAGRID.DATAGRID_PCS_D1);
            simgrid.Add(DATAGRID.DATAGRID_PCS_D0);
        }
       
        private void CreateSimulationFile()
        {
            var FullFilename = _filePath + _filename;

            if (File.Exists(FullFilename))
            {
                File.Delete(FullFilename);
            }
            var fsW = new FileStream(FullFilename, FileMode.Create, FileAccess.Write);
            var streamwriter = new StreamWriter(fsW);

            streamwriter.WriteLine("Name     ATF1502;");
            streamwriter.WriteLine("PartNo   00;");
            streamwriter.WriteLine(String.Format("Date     {0};", DateTime.Now.ToString("MM/dd/yyyy")));
            streamwriter.WriteLine("Revision 01;");
            streamwriter.WriteLine("Designer Engineer;");
            streamwriter.WriteLine("Company  ABS Data Systems, Inc;");
            streamwriter.WriteLine("Assembly None;");
            streamwriter.WriteLine("Location ;");
            streamwriter.WriteLine("Device   f1502ispplcc44;");
            streamwriter.WriteLine("");

            streamwriter.WriteLine("/*Memory map, CPU-visible:*/");
            streamwriter.WriteLine("/*0x0000 - 0x7FEF : RAM*/");
            streamwriter.WriteLine("/*0x7FF0 - 0x7FFD : Peripheral Select Controller*/");
            streamwriter.WriteLine("/*0x7FFE          : Interrupt Controller*/");
            streamwriter.WriteLine("/*0x7FFF          : Page Register*/");
            streamwriter.WriteLine("/*0x8000 - 0xFFFF : ROM*/");
            var header = "ORDER: ";

            var count = simgrid.Count - 1;
            var c = 0;
            foreach (var s in simgrid)
            {
                header += GetDisplayValue(s);
                if (c != count)
                {
                    header += ", ";
                }
                else
                {
                    header += "; ";
                }
                c++;
            }
            //streamwriter.WriteLine("ORDER: A0, A1, A2, A3, A4, A5, A6, A10_A7, A14_A11, A15, RBW, PGM_Mode,  RAM_nCE, RAM_nOE, ROM_nCE, ROM_nOE, PSC_Cntr_CS, PGR_CS, Int_Cntrl_CS; ");
            streamwriter.WriteLine(header);
            streamwriter.WriteLine("");
            streamwriter.WriteLine("");
            streamwriter.WriteLine("VECTORS:");

            foreach (var line in Outputdata)
            {
                streamwriter.WriteLine(line);
            }
            streamwriter.WriteLine("");
            streamwriter.WriteLine("");
            streamwriter.Flush();
            streamwriter.Close();
            fsW.Close();

        }
        private string GetDisplayValue(DATAGRID gridvalue)
        {
            var results = "";
            switch (gridvalue)
            {
                case DATAGRID.DATAGRID_A0:
                    results = "A0";
                    break;
                case DATAGRID.DATAGRID_A1:
                    results = "A1";
                    break;
                case DATAGRID.DATAGRID_A2:
                    results = "A2";
                    break;
                case DATAGRID.DATAGRID_A3:
                    results = "A3";
                    break;
                case DATAGRID.DATAGRID_A4:
                    results = "A4";
                    break;
                case DATAGRID.DATAGRID_A5:
                    results = "A5";
                    break;
                case DATAGRID.DATAGRID_A6:
                    results = "A6";
                    break;
                case DATAGRID.DATAGRID_A15:
                    results = "A15";
                    break;
                case DATAGRID.DATAGRID_A10_A7:
                    results = "A10_7";
                    break;
                case DATAGRID.DATAGRID_A14_A11:
                    results = "A14_11";
                    break;
                case DATAGRID.DATAGRID_RBW:
                    results = "RWB";
                    break;
                case DATAGRID.DATAGRID_RDY:
                    results = "RDY";
                    break;
                case DATAGRID.DATAGRID_PGM_MODE:
                    results = "PGM";
                    break;
                case DATAGRID.DATAGRID_JLINK:
                    results = "JLNK";
                    break;
                case DATAGRID.DATAGRID_PGR_CS:
                    results = "PGRCS";
                    break;
                case DATAGRID.DATAGRID_INT_CNTRL_CS:
                    results = "INTCS";
                    break;
                case DATAGRID.DATAGRID_PSC_CNTR_CS:
                    results = "PSCCS";
                    break;
                case DATAGRID.DATAGRID_ROM_NCE:
                    results = "ROMCE";
                    break;
                case DATAGRID.DATAGRID_ROM_NOE:
                    results = "ROMOE";
                    break;
                case DATAGRID.DATAGRID_RAM_NCE:
                    results = "RAMCE";
                    break;
                case DATAGRID.DATAGRID_RAM_NOE:
                    results = "RAMOE";
                    break;
                case DATAGRID.DATAGRID_BE:
                    results = "BE";
                    break;
                case DATAGRID.DATAGRID_PCS_D3:
                    results = "PD3";
                    break;
                case DATAGRID.DATAGRID_PCS_D2:
                    results = "PD2";
                    break;
                case DATAGRID.DATAGRID_PCS_D1:
                    results = "PD1";
                    break;
                case DATAGRID.DATAGRID_PCS_D0:
                    results = "PD0";
                    break;
            }
            ;
            return results;
        }
        private string? GetDataValue(DATAGRID gridvalue, TestTable value, bool inputValueFlag)
        {
            var results = "";
            switch (gridvalue)
            {
                case DATAGRID.DATAGRID_A0:
                    results = value.A0;
                    break;
                case DATAGRID.DATAGRID_A1:
                    results = value.A1;
                    break;
                case DATAGRID.DATAGRID_A2:
                    results = value.A2;
                    break;
                case DATAGRID.DATAGRID_A3:
                    results = value.A3;
                    break;
                case DATAGRID.DATAGRID_A4:
                    results = value.A4;
                    break;
                case DATAGRID.DATAGRID_A5:
                    results = value.A5;
                    break;
                case DATAGRID.DATAGRID_A6:
                    results = value.A6;
                    break;
                case DATAGRID.DATAGRID_A15:
                    results = value.A15;
                    break;
                case DATAGRID.DATAGRID_A10_A7:
                    results = value.A10_A7;
                    break;
                case DATAGRID.DATAGRID_A14_A11:
                    results = value.A14_A11;
                    break;
                case DATAGRID.DATAGRID_RBW:
                    results = value.RWB;
                    break;
                case DATAGRID.DATAGRID_RDY:
                    results = value.RDY;
                    break;
                case DATAGRID.DATAGRID_PGM_MODE:
                    results = value.PGMMODE;
                    break;
                case DATAGRID.DATAGRID_JLINK:
                    results = value.JLNK;
                    break;
                case DATAGRID.DATAGRID_PGR_CS:
                    results = value.PGRCS;
                    break;
                case DATAGRID.DATAGRID_INT_CNTRL_CS:
                    results = value.INTCS;
                    break;
                case DATAGRID.DATAGRID_PSC_CNTR_CS:
                    results = value.PSCCS;
                    break;
                case DATAGRID.DATAGRID_ROM_NCE:
                    results = value.ROMCE;
                    break;
                case DATAGRID.DATAGRID_ROM_NOE:
                    results = value.ROMOE;
                    break;
                case DATAGRID.DATAGRID_RAM_NCE:
                    results = value.RAMCE;
                    break;
                case DATAGRID.DATAGRID_RAM_NOE:
                    results = value.RAMOE;
                    break;
                case DATAGRID.DATAGRID_BE:
                    results = value.BE;
                    break;
                case DATAGRID.DATAGRID_PCS_D3:
                    results = value.PD3;
                    break;
                case DATAGRID.DATAGRID_PCS_D2:
                    results = value.PD2;
                    break;
                case DATAGRID.DATAGRID_PCS_D1:
                    results = value.PD1;
                    break;
                case DATAGRID.DATAGRID_PCS_D0:
                    results = value.PD0;
                    break;
                default:
                    results = "";
                    break;
            }
            if(inputValueFlag)
            {
                if(results == "H")
                    results = "1";
                if (results == "L")
                    results = "0";
            }
            return results;
        }
        private void PopulateTestTable()
        {
            
            testtable =
            [
                //Memory map, CPU-visible:
                //0x0000 - 0x7FEF : RAM
                //0x7FF0 - 0x7FFD : Peripheral Select Controller
                //0x7FFE          : Interrupt Controller
                //0x7FFF          : Page Register
                //0x8000 - 0xFFFF : ROM

                // Standard operation mode
                new TestTable().CreateTestPoint(1,"0000", JLNKMODE_OFF, RUNMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_L,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(2,"8000", JLNKMODE_OFF, RUNMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_L, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(3,"0000", JLNKMODE_OFF, RUNMODE, READMODE,  JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_L,RAMOE_L, BE_H),
                new TestTable().CreateTestPoint(4,"8000", JLNKMODE_OFF, RUNMODE, READMODE,  JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_L, ROMOE_L, RAMCS_H,RAMOE_H, BE_H),

                // Test Special memory loacation
                // Speciality Address
                                // Speciality Ad
                new TestTable().CreateTestPoint(5,"7FF0",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(6,"7FF1",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(7,"7FF2",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(8,"7FF3",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(9,"7FF4",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(10,"7FF5",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(11,"7FF6",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(12,"7FF7",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(13,"7FF8",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(14,"7FF9",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(15,"7FFA",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(16,"7FFB",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(17,"7FFC",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(18,"7FFD",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(19,"7FFE",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_L, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(20,"7FFF",  JLNKMODE_OFF, RUNMODE,WRITEMODE, JLNKMODE_OFF, PRGCS_L, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                

                // Speciality Address                                                                                                               
                                // Speciality Ad
                new TestTable().CreateTestPoint(21,"7FF0", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(22,"7FF1", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(23,"7FF2", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(24,"7FF3", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(25,"7FF4", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(26,"7FF5", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(27,"7FF6", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(28,"7FF7", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(29,"7FF8", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(30,"7FF9", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(31,"7FFA", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(32,"7FFB", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(33,"7FFC", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(34,"7FFD", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(35,"7FFE", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_H, IntCS_L, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),
                new TestTable().CreateTestPoint(36,"7FFF", JLNKMODE_OFF, RUNMODE, READMODE,JLNKMODE_OFF, PRGCS_L, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_H),


                // Programming mode
                // Standard operation mode
                // Programming mode                // Standard operation mode                                                       
                new TestTable().CreateTestPoint(37,"0000", JLNKMODE_OFF, PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_L,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(38,"8000", JLNKMODE_OFF, PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_L, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(39,"0000", JLNKMODE_OFF, PGMMODE, READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_L,RAMOE_L, BE_L),
                new TestTable().CreateTestPoint(40,"8000", JLNKMODE_OFF, PGMMODE, READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_H, ROMCS_L, ROMOE_L, RAMCS_H,RAMOE_H, BE_L),
                                                                                                                                             
                new TestTable().CreateTestPoint(41,"7FF1", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(42,"7FF2", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(43,"7FF3", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(44,"7FF4", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(45,"7FF5", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(46,"7FF6", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(47,"7FF7", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(48,"7FF8", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(49,"7FF9", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(50,"7FFA", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(51,"7FFB", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(52,"7FFC", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(53,"7FFD", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(54,"7FFE", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_H, IntCS_L, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(55,"7FFF", JLNKMODE_OFF,PGMMODE, WRITEMODE, JLNKMODE_OFF, PRGCS_L, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                // Speciality Address                                                                                               
                new TestTable().CreateTestPoint(56,"7FF1", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(57,"7FF2", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(58,"7FF3", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(59,"7FF4", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(60,"7FF5", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(61,"7FF6", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(62,"7FF7", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(63,"7FF8", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(64,"7FF9", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(65,"7FFA", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(66,"7FFB", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(67,"7FFC", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(68,"7FFD", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_H, PSCCS_L, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(69,"7FFE", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_H, IntCS_L, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
                new TestTable().CreateTestPoint(70,"7FFF", JLNKMODE_OFF, PGMMODE,READMODE, JLNKMODE_OFF, PRGCS_L, IntCS_H, PSCCS_H, ROMCS_H, ROMOE_H, RAMCS_H,RAMOE_H, BE_L),
            ];
        }
        private void btn_FromTable_Click(object sender, EventArgs e)
        {
            PopulateTestTable();
            Outputdata = new List<string>();

            foreach (TestTable table in testtable)
            {
                var inputValueFlag = true;
                var SimValue = "";
                var comment = "/* ";
                foreach (var s in simgrid)
                {
                    if (s == DATAGRID.DATAGRID_ROM_NCE)
                    {
                        inputValueFlag = false;
                        SimValue += "   ";
                    }
                    
                    SimValue += GetDataValue(s, table, inputValueFlag) + " ";

                   comment += GetDisplayValue(s)+ " = " + GetDataValue(s, table, inputValueFlag) + " ";
                }
                comment += " */";
                Outputdata.Add(comment);
                Outputdata.Add(SimValue);
                CreateSimulationFile();
                Close();
            }
        }
     }
}