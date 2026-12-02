
namespace ABS_Data_Systems
{
    public class Cls_Serial
    {
        struct Serial_Object
        {
            public string Port_Name;
            public System.IO.Ports.SerialPort Serial_Port;
            public List<string> Data;
            public string Buffer;
            public int State;
            public int Reset_State;
        }

        private Serial_Object Serial_Port_Device = new Serial_Object();

        public string[] GetListofCommDevices()
        {
            return System.IO.Ports.SerialPort.GetPortNames();
        }
        /*
         * This function starts the process of initializing the Modem system.
         */
        public bool Initialize(string Com_Port_Address)
        {
            bool Results = false;
            // Close any open ports before resetting.

            try
            {
                System.IO.Ports.SerialPort Serial_Port = new System.IO.Ports.SerialPort(Com_Port_Address, 115200, System.IO.Ports.Parity.None, 8, System.IO.Ports.StopBits.One);
                Serial_Port.Handshake = System.IO.Ports.Handshake.None;
                Serial_Port.ReadBufferSize = 102400;
                Serial_Port.DataReceived += new System.IO.Ports.SerialDataReceivedEventHandler(port_DataReceived);

                Serial_Port_Device.Port_Name = Com_Port_Address;
                Serial_Port_Device.Serial_Port = Serial_Port;

                if (Serial_Port_Device.Serial_Port.IsOpen == false)
                    Serial_Port_Device.Serial_Port.Open();

                Serial_Port_Device.Data = new List<string>();
                Serial_Port_Device.Reset_State = 0;
                Serial_Port_Device.State = 0;
                Results = true;
            }
            catch { }
            return Results;
        }

        /*
         * This function handles the recived interrupt data from the serial port
         * and places it in the correct Modem handler
         */
        private void port_DataReceived(object sender, System.IO.Ports.SerialDataReceivedEventArgs e)
        {
            System.IO.Ports.SerialPort This_Modem = (System.IO.Ports.SerialPort)sender;
            byte[] Buffer = new byte[Serial_Port_Device.Serial_Port.BytesToRead];
            Serial_Port_Device.Serial_Port.Read(Buffer, 0, Serial_Port_Device.Serial_Port.BytesToRead);
            System.Text.ASCIIEncoding Data = new System.Text.ASCIIEncoding();
            Serial_Port_Device.Buffer += Data.GetString(Buffer);

            // This splits up the data
            string[] Response_List;
            Response_List = Serial_Port_Device.Buffer.Split('\n');
            for (int i = 0; i < Response_List.Length; i++)
            {
                if (Response_List[i].IndexOf("\r") > 0)
                    Serial_Port_Device.Data.Add(Response_List[i] += "\n");
                else
                    Serial_Port_Device.Buffer = Response_List[i];
            }
        }


        /*
         * This function tracks the modem and it's current state. It also handles the processing of a modem enduced transaction
         */
        public bool Data_Available()
        {
            bool Results = false;

            if (Serial_Port_Device.Data.Count > 0)
                Results = true;
            return Results;
        }

        public string Read_Line()
        {
            string Results = Serial_Port_Device.Data[0];

            Serial_Port_Device.Data.Remove(Results);
            return Results;
        }

        public void WriteDelayed(string Data)
        {
            try
            {
                Data += Environment.NewLine;
                System.Text.ASCIIEncoding Encode = new System.Text.ASCIIEncoding();

                byte[] Xmit_Buffer = Encode.GetBytes(Data);
                foreach (byte b in Xmit_Buffer)
                {
                    byte[] barray = new byte[1];
                    barray[0] = b;
                    System.Threading.Thread.Sleep(2);
                    Serial_Port_Device.Serial_Port.Write(barray, 0, 1);
                }

            }
            catch { }
        }

        public void Write(string Data)
        {
            try
            {
                Data += Environment.NewLine;
                System.Text.ASCIIEncoding Encode = new System.Text.ASCIIEncoding();

                byte[] Xmit_Buffer = Encode.GetBytes(Data);
                Serial_Port_Device.Serial_Port.Write(Xmit_Buffer, 0, Xmit_Buffer.Length);
            }
            catch { }
        }
    }
}
