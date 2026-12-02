using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Diagnostics;

namespace ABS_Data_Systems
{
    public class Error_Handler
    {
        /// <Function_Name>
        /// New
        /// </Function_Name>
        /// <Summary>
        /// This function Creates a new Error Log Entry in Event Log. It also sends an Email to the customer and support staff
        /// noitifing them an error occurs and that the Merchant Server needs attention.
        /// 
        /// If there is a catastrophic error, a message box will appear and the application will stop running waiting for someone
        /// to pay attention.
        /// </Summary>
        public static void New(string Class_Module_Name, string Function_Name, string Error, int Error_Number)
        {
            string Message = "";
            try
            {
                Message = "Class Module: " + Class_Module_Name + "\r\n";
                Message += "Function Name: " + Function_Name + "\r\n";
                Message += "Reported the Following Error: " + Error+ "\r\n";
                Send_Email(Message);
                EventLog EventLog = new EventLog();
                EventLog.Log = "Application";
                EventLog.WriteEntry("Merchant Server", Message, EventLogEntryType.Error, Error_Number);
            }
            catch
            {
                // Getting Here mean that we have a castrophic error.
                System.Windows.Forms.MessageBox.Show(Message, "Merchange Server - castrophic error");
            }
        }

        /// <Function_Name>
        /// New_Event
        /// </Function_Name>
        /// <Summary>
        /// This function Creates a new Error Log Entry in Event Log. 
        ///
        /// This will primarily be used for diagnostics
        /// 
        /// </Summary>
        public static void NewEvent(string Message)
        {
            try
            {
                EventLog EventLog = new EventLog();
                EventLog.Log = "Application";
                EventLog.WriteEntry("Merchant Server - Diagnostics", Message, EventLogEntryType.Information);
            }
            catch
            {
                // Getting Here mean that we have a castrophic error.
                System.Windows.Forms.MessageBox.Show(Message, "Merchange Server - castrophic error");
            }
        }

        /// <Function_Name>
        /// Send_Email
        /// </Function_Name>
        /// <Summary>
        /// This function sends an
        /// If there is a catastrophic error, a message box will appear and the application will stop running waiting for someone
        /// to pay attention.
        /// Just before the message box is displayed, an noitification email will be sent.
        /// </Summary>
        public static void Send_Email(string Message)
        {
            try
            {
                System.Net.Mail.MailMessage Mail_Message = new System.Net.Mail.MailMessage("YOUR_FROM_ADDRESS", "YOUR_TO_ADDRESS");
#if DEBUG
                System.Diagnostics.Debug.Print(Message);
#else
                Mail_Message.To.Add("YOUR_NOTIFY_ADDRESS");
#endif
                Mail_Message.Subject = "Indulge Media Merchant Server - Error";
                Mail_Message.Body = "The following Error Occured on:" + System.DateTime.Now.ToShortDateString() + " " + System.DateTime.Now.ToShortTimeString() + "\r\n";
                Mail_Message.Body += Message;
                Mail_Message.Priority = System.Net.Mail.MailPriority.High;

                System.Net.Mail.SmtpClient Smtp_Client = new System.Net.Mail.SmtpClient("smtp.gmail.com");
                Smtp_Client.Port = 587;
                Smtp_Client.Credentials = new System.Net.NetworkCredential("YOUR_SMTP_USER", "YOUR_SMTP_PASSWORD");
                Smtp_Client.EnableSsl = true;
                Smtp_Client.Send(Mail_Message);
            }
            catch (Exception ex)
            {
                // If we get where thie we have bigger issues as we can not communication with an email server.
                System.Windows.Forms.MessageBox.Show(ex.ToString(), "Merchange Server - Send Email Error");
            }
        }
    }
}
