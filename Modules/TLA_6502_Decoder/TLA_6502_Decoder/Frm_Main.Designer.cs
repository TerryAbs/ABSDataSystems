namespace TLA_6502_Decoder
{
    partial class Frm_Main
    {
        /// <summary>
        ///  Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        ///  Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        ///  Required method for Designer support - do not modify
        ///  the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            Btn_Decode = new Button();
            SuspendLayout();
            // 
            // Btn_Decode
            // 
            Btn_Decode.Location = new Point(99, 20);
            Btn_Decode.Name = "Btn_Decode";
            Btn_Decode.Size = new Size(80, 24);
            Btn_Decode.TabIndex = 0;
            Btn_Decode.Text = "Decode";
            Btn_Decode.UseVisualStyleBackColor = true;
            Btn_Decode.Click += Btn_Decode_Click;
            // 
            // Frm_Main
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(284, 59);
            Controls.Add(Btn_Decode);
            Name = "Frm_Main";
            StartPosition = FormStartPosition.CenterParent;
            Text = "TLA 6502 Decoder Application";
            Load += Frm_Main_Load;
            ResumeLayout(false);
        }

        #endregion

        private Button Btn_Decode;
    }
}