namespace Vintage_Computer_Tester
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
            lst_Scripts = new ListBox();
            btn_Execute_Script = new Button();
            cbo_Ports = new ComboBox();
            label1 = new Label();
            label2 = new Label();
            btn_Load_Scripts = new Button();
            folderBrowserDialog1 = new FolderBrowserDialog();
            label3 = new Label();
            lst_Status = new ListBox();
            chk_SingleStep = new CheckBox();
            btnContinue = new Button();
            SuspendLayout();
            // 
            // lst_Scripts
            // 
            lst_Scripts.FormattingEnabled = true;
            lst_Scripts.ItemHeight = 15;
            lst_Scripts.Location = new Point(3, 107);
            lst_Scripts.Name = "lst_Scripts";
            lst_Scripts.Size = new Size(243, 274);
            lst_Scripts.TabIndex = 0;
            // 
            // btn_Execute_Script
            // 
            btn_Execute_Script.Location = new Point(171, 9);
            btn_Execute_Script.Name = "btn_Execute_Script";
            btn_Execute_Script.Size = new Size(75, 23);
            btn_Execute_Script.TabIndex = 1;
            btn_Execute_Script.Text = "Run Script";
            btn_Execute_Script.UseVisualStyleBackColor = true;
            btn_Execute_Script.Click += btn_Execute_Script_Click;
            // 
            // cbo_Ports
            // 
            cbo_Ports.FormattingEnabled = true;
            cbo_Ports.Location = new Point(12, 35);
            cbo_Ports.Name = "cbo_Ports";
            cbo_Ports.Size = new Size(121, 23);
            cbo_Ports.TabIndex = 2;
            // 
            // label1
            // 
            label1.Location = new Point(3, 81);
            label1.Name = "label1";
            label1.Size = new Size(211, 23);
            label1.TabIndex = 3;
            label1.Text = "Scripts";
            label1.TextAlign = ContentAlignment.TopCenter;
            // 
            // label2
            // 
            label2.Location = new Point(12, 9);
            label2.Name = "label2";
            label2.Size = new Size(121, 23);
            label2.TabIndex = 4;
            label2.Text = "Com Ports";
            label2.TextAlign = ContentAlignment.TopCenter;
            // 
            // btn_Load_Scripts
            // 
            btn_Load_Scripts.Location = new Point(220, 81);
            btn_Load_Scripts.Name = "btn_Load_Scripts";
            btn_Load_Scripts.Size = new Size(26, 23);
            btn_Load_Scripts.TabIndex = 5;
            btn_Load_Scripts.Text = "...";
            btn_Load_Scripts.UseVisualStyleBackColor = true;
            btn_Load_Scripts.Click += btn_Load_Scripts_Click;
            // 
            // label3
            // 
            label3.Location = new Point(281, 11);
            label3.Name = "label3";
            label3.Size = new Size(513, 23);
            label3.TabIndex = 7;
            label3.Text = "Status";
            label3.TextAlign = ContentAlignment.TopCenter;
            // 
            // lst_Status
            // 
            lst_Status.FormattingEnabled = true;
            lst_Status.ItemHeight = 15;
            lst_Status.Location = new Point(281, 35);
            lst_Status.Name = "lst_Status";
            lst_Status.Size = new Size(513, 334);
            lst_Status.TabIndex = 8;
            // 
            // chk_SingleStep
            // 
            chk_SingleStep.AutoSize = true;
            chk_SingleStep.Location = new Point(171, 39);
            chk_SingleStep.Name = "chk_SingleStep";
            chk_SingleStep.Size = new Size(95, 19);
            chk_SingleStep.TabIndex = 9;
            chk_SingleStep.Text = "Stop at Delay";
            chk_SingleStep.UseVisualStyleBackColor = true;
            // 
            // btnContinue
            // 
            btnContinue.Location = new Point(171, 55);
            btnContinue.Name = "btnContinue";
            btnContinue.Size = new Size(84, 23);
            btnContinue.TabIndex = 10;
            btnContinue.Text = "Contiune";
            btnContinue.UseVisualStyleBackColor = true;
            btnContinue.Click += btnContinue_Click;
            // 
            // Frm_Main
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(806, 450);
            Controls.Add(btnContinue);
            Controls.Add(chk_SingleStep);
            Controls.Add(lst_Status);
            Controls.Add(label3);
            Controls.Add(btn_Load_Scripts);
            Controls.Add(label2);
            Controls.Add(label1);
            Controls.Add(cbo_Ports);
            Controls.Add(btn_Execute_Script);
            Controls.Add(lst_Scripts);
            Name = "Frm_Main";
            StartPosition = FormStartPosition.CenterParent;
            Text = "Vintage Computer Test Application";
            Load += Frm_Main_Load;
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private ListBox lst_Scripts;
        private Button btn_Execute_Script;
        private ComboBox cbo_Ports;
        private Label label1;
        private Label label2;
        private Button btn_Load_Scripts;
        private FolderBrowserDialog folderBrowserDialog1;
        private Label label3;
        private ListBox lst_Status;
        private CheckBox chk_SingleStep;
        private Button btnContinue;
    }
}