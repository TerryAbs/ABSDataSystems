using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Diagnostics.Contracts;
using System.Linq;
using System.Net;
using System.Text;
using System.Threading.Channels;
using System.Threading.Tasks;
using NAudio.Wave;

namespace Vintage_Computer_Tester
{
    public class ScriptProcessor
    {
        private static void ContinueButton(Button btnContinue)
        {
            btnContinue.Text = "Waiting";
            do
            {
                Application.DoEvents();
            } while (btnContinue.Text == "Waiting");
        }
        private static string PostMessageaToUser(ListBox lst_Status, string msg)
        {
            Debug.Print(msg);
            lst_Status.Items.Add(msg);
            lst_Status.SelectedIndex = lst_Status.Items.Count - 1;
            lst_Status.Update();
            return msg;
        }
        private static string CleanUpCmd(string str)
        {
            var results = str.Replace("\t", " ");   // Convert tabs to Spaces
            while (results.IndexOf("  ") >= 0)
            {
                results = results.Replace("  ", " ");    // Remove extra spaces
            }
            results = results.TrimStart();          // Trim spaces in the from of the command
            return results;
        }
        public static void WriteToDevice(ListBox lst_Status, ref ABS_Data_Systems.Cls_Serial ABSSerial, string cmd, bool singleStepMode, Button btnContinue, bool UseDelay = false)
        {
            if (UseDelay)
            {
                ABSSerial.WriteDelayed(cmd.ToString());
            }
            else
            {
                ABSSerial.Write(cmd.ToString());
            }

            // Give the slower devices time to process and respond
            if (!singleStepMode)
            {
                Thread.Sleep(100);
            }
            else
            {
                ContinueButton(btnContinue);
            }

            var response = "";

            while (ABSSerial.Data_Available())
            {
                response += ABSSerial.Read_Line();
            }
            PostMessageaToUser(lst_Status, "Response: " + response);
        }


        public static void ProcessScript(string[] commands, ListBox lst_Status, ref ABS_Data_Systems.Cls_Serial ABSSerial, bool singleStepMode, Button btnContinue)
        {
            var cmd = "";
            string[] AppCmd;

            foreach (var cmds in commands)
            {
                //# This is a test Script for testing the Relay board via the CPU_Board_Emulator hardware.
                //# Script Language

                //# The pound character is used for comments
                //# The Exclamation character is used to by the script language processor for specialized commands.
                //# Example: !Delay 100 (is in seconds)
                //# See source code for a more detailed list of commands.
                var temp = CleanUpCmd(cmds.TrimStart());
                if (temp.Length > 0)
                {
                    // Make sure the first character is not a space.

                    cmd = temp.ToString().Substring(0, 1);
                    switch (cmd)
                    {
                        case "#":
                            PostMessageaToUser(lst_Status, cmds.ToString());
                            break;
                        case "!":
                            // This make application specific commands that will not be sent to the target.
                            AppCmd = cmds.ToString().Substring(1, cmds.ToString().Length - 1).ToUpper().Split(' ');
                            if (AppCmd.Length > 0)
                            {
                                switch (AppCmd[0])
                                {
                                    case "DELAY":
                                        var defaultDelay = 1;
                                        if (AppCmd.Length > 1)
                                        {
                                            defaultDelay = Convert.ToInt32(AppCmd[1]);
                                        }
                                        // Convert to Seconds
                                        var msg = string.Format("Delay {0} Second(s)", defaultDelay);
                                        PostMessageaToUser(lst_Status, msg);
                                        defaultDelay *= 1000;
                                        System.Threading.Thread.Sleep(defaultDelay);
                                        break;
                                    case "LOADIMAGE":       // This is a special Commands for the Mini Graphics display (MG)
                                        // Parse Image date code.
                                        var image1 = (Bitmap)Image.FromFile(AppCmd[1], true);
                                        var imageWidth = image1.Width;
                                        var imageHeight = image1.Height;
                                        for (var row = 0; row < imageHeight; row++)
                                        {
                                            for (var col = 0; col < imageWidth; col++)
                                            {
                                                var pixelColor = image1.GetPixel(col, row);
                                                WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, string.Format("MGSETPIXELRGB {0} {1} {2} {3} {4}", row, col, pixelColor.R, pixelColor.G, pixelColor.B)), singleStepMode, btnContinue);
                                            }
                                        }
                                        break;
                                    case "LOADSOUND":
                                        string filePath = AppCmd[1];
                                        using (var reader = new AudioFileReader(filePath))
                                        {
                                            System.Diagnostics.Debug.Print($"File: {filePath}");
                                            System.Diagnostics.Debug.Print($"Length: {reader.Length}");
                                            System.Diagnostics.Debug.Print($"Total Time: {reader.TotalTime}");
                                            System.Diagnostics.Debug.Print($"Wave Format: {reader.WaveFormat}");

                                            float[] buffer = new float[reader.WaveFormat.SampleRate * reader.WaveFormat.Channels];
                                            int[] VintageSoundcard = new int[reader.WaveFormat.SampleRate * reader.WaveFormat.Channels];
                                            int samplesRead;

                                            while ((samplesRead = reader.Read(buffer, 0, buffer.Length)) > 0)
                                            {
                                                // This example is Wave Format: 32 bit IEEFloat: 44100Hz 1 channels
                                                float max = buffer.Max(element => Math.Abs(element));
                                                float min = buffer.Min(element => -element);
                                                float total = max + Math.Abs(min);
                                                float conversion = total / 4096;

                                                // Process the audio data in 'buffer' here
                                                // For now, just output the number of samples read
                                                System.Diagnostics.Debug.Print($"Read {samplesRead} samples");
                                                // Convert to Sound Card Data
                                                for (var i = 0; i < buffer.Count(); i++)
                                                {
                                                    int value = System.Convert.ToInt16((buffer[i] / conversion) + 2048);
                                                    if (value > 4096)
                                                    {
                                                        value = 4095;
                                                    }

                                                    VintageSoundcard[i] = value;
                                                }
                                                break;
                                            }
                                            var Address = 0;
                                            var Channel = 1;
                                            var data = "";
                                            var counter = 1;
                                            for (var i = 0; i < 1250; i++)
                                            {
                                                data += VintageSoundcard[i].ToString();

                                                if (counter == 4)
                                                {
                                                    WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, string.Format("WriteSram {0} {1} {2}", Channel, Address,  data)), singleStepMode, btnContinue);
                                                    System.Threading.Thread.Sleep(500);
                                                    data = "";
                                                    Address += 4;
                                                    counter = 0;
                                                }
                                                else
                                                {
                                                    data += " ";
                                                }
                                                counter++;
                                            }
                                            
                                        }
                                        break;
                                        case "WRITE":
                                        case "READ":
                                        var NoSpecialCmd = cmds.ToString().Replace("!","");
                                        WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, NoSpecialCmd ), singleStepMode, btnContinue, true);
                                        break;
                                }
                            }
                            break;
                        case "~":
                            // '~' Indicates commands that contain special arguments that the code will translate to the command sent to the device.

                            AppCmd = cmds.ToString().Substring(1, cmds.ToString().Length - 1).ToUpper().Split(' ');
                            if (AppCmd.Length > 0)
                            {
                                switch (AppCmd[0])
                                {
                                    case "SETTIME":

                                        if (AppCmd.Length > 1)
                                        {
                                            if (AppCmd[1].ToUpper() == "NOW")
                                            {
                                                WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, string.Format("SetTime {0}", DateTime.Now.ToString("MM:dd:yyyy:hh:mm:ss"))), singleStepMode, btnContinue);
                                            }
                                        }
                                        break;
                                    case "TIMER":
                                        var index = 1;
                                        if (AppCmd.Length > 1)
                                        {
                                            index = Convert.ToInt32(AppCmd[1]);
                                            if (AppCmd[2].ToUpper().IndexOf("NOW+") >= 0)
                                            {
                                                var seconds = Convert.ToInt32(AppCmd[2].Substring(4, length: AppCmd[2].Length - 4));
                                                // Convert to Seconds

                                                WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, string.Format("Timer {0} {1}", index, DateTime.Now.AddSeconds(seconds).ToString("MM:dd:yyyy:hh:mm:ss"))), singleStepMode, btnContinue);
                                            }

                                        }
                                        break;
                                }
                            }
                            break;
                        default:
                            WriteToDevice(lst_Status, ref ABSSerial, PostMessageaToUser(lst_Status, cmds.ToString()), singleStepMode, btnContinue);
                            break;
                    }
                }
            }
        }
    }
}