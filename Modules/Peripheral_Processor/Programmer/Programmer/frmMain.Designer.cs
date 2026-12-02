namespace Programmer
{
    partial class frmMain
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
            label2 = new Label();
            cbo_Ports = new ComboBox();
            btn_Program = new Button();
            progressBar1 = new ProgressBar();
            btn_SelectFile = new Button();
            label1 = new Label();
            label3 = new Label();
            label4 = new Label();
            lb_Page = new Label();
            lb_Address = new Label();
            lb_Data = new Label();
            lb_Status = new Label();
            label5 = new Label();
            btn_Exit = new Button();
            btn_Read = new Button();
            groupBox1 = new GroupBox();
            rbFile_C = new RadioButton();
            groupBox1.SuspendLayout();
            SuspendLayout();
            // 
            // label2
            // 
            label2.Location = new Point(12, 9);
            label2.Name = "label2";
            label2.Size = new Size(121, 23);
            label2.TabIndex = 6;
            label2.Text = "Com Ports";
            label2.TextAlign = ContentAlignment.TopCenter;
            // 
            // cbo_Ports
            // 
            cbo_Ports.FormattingEnabled = true;
            cbo_Ports.Location = new Point(12, 35);
            cbo_Ports.Name = "cbo_Ports";
            cbo_Ports.Size = new Size(121, 23);
            cbo_Ports.TabIndex = 5;
            // 
            // btn_Program
            // 
            btn_Program.Location = new Point(315, 9);
            btn_Program.Name = "btn_Program";
            btn_Program.Size = new Size(75, 23);
            btn_Program.TabIndex = 7;
            btn_Program.Text = "Program";
            btn_Program.UseVisualStyleBackColor = true;
            btn_Program.Click += btn_Program_Click;
            // 
            // progressBar1
            // 
            progressBar1.Location = new Point(12, 244);
            progressBar1.Name = "progressBar1";
            progressBar1.Size = new Size(379, 23);
            progressBar1.TabIndex = 8;
            // 
            // btn_SelectFile
            // 
            btn_SelectFile.Location = new Point(139, 34);
            btn_SelectFile.Name = "btn_SelectFile";
            btn_SelectFile.Size = new Size(25, 24);
            btn_SelectFile.TabIndex = 9;
            btn_SelectFile.Text = "...";
            btn_SelectFile.UseVisualStyleBackColor = true;
            // 
            // label1
            // 
            label1.AutoSize = true;
            label1.Location = new Point(181, 34);
            label1.Name = "label1";
            label1.Size = new Size(33, 15);
            label1.TabIndex = 10;
            label1.Text = "Page";
            // 
            // label3
            // 
            label3.AutoSize = true;
            label3.Location = new Point(181, 58);
            label3.Name = "label3";
            label3.Size = new Size(49, 15);
            label3.TabIndex = 11;
            label3.Text = "Address";
            // 
            // label4
            // 
            label4.AutoSize = true;
            label4.Location = new Point(12, 145);
            label4.Name = "label4";
            label4.Size = new Size(31, 15);
            label4.TabIndex = 12;
            label4.Text = "Data";
            // 
            // lb_Page
            // 
            lb_Page.BackColor = SystemColors.ActiveCaption;
            lb_Page.Location = new Point(233, 35);
            lb_Page.Name = "lb_Page";
            lb_Page.Size = new Size(53, 15);
            lb_Page.TabIndex = 13;
            // 
            // lb_Address
            // 
            lb_Address.BackColor = SystemColors.ActiveCaption;
            lb_Address.Location = new Point(233, 58);
            lb_Address.Name = "lb_Address";
            lb_Address.Size = new Size(53, 15);
            lb_Address.TabIndex = 14;
            // 
            // lb_Data
            // 
            lb_Data.BackColor = SystemColors.ActiveCaption;
            lb_Data.Location = new Point(13, 160);
            lb_Data.Name = "lb_Data";
            lb_Data.Size = new Size(378, 81);
            lb_Data.TabIndex = 15;
            // 
            // lb_Status
            // 
            lb_Status.BackColor = SystemColors.ActiveCaption;
            lb_Status.Location = new Point(64, 271);
            lb_Status.Name = "lb_Status";
            lb_Status.Size = new Size(327, 14);
            lb_Status.TabIndex = 17;
            // 
            // label5
            // 
            label5.AutoSize = true;
            label5.Location = new Point(12, 270);
            label5.Name = "label5";
            label5.Size = new Size(39, 15);
            label5.TabIndex = 16;
            label5.Text = "Status";
            // 
            // btn_Exit
            // 
            btn_Exit.Location = new Point(315, 58);
            btn_Exit.Name = "btn_Exit";
            btn_Exit.Size = new Size(75, 23);
            btn_Exit.TabIndex = 18;
            btn_Exit.Text = "Exit";
            btn_Exit.UseVisualStyleBackColor = true;
            btn_Exit.Click += btn_Exit_Click;
            // 
            // btn_Read
            // 
            btn_Read.Location = new Point(315, 34);
            btn_Read.Name = "btn_Read";
            btn_Read.Size = new Size(75, 23);
            btn_Read.TabIndex = 19;
            btn_Read.Text = "Read";
            btn_Read.UseVisualStyleBackColor = true;
            btn_Read.Click += btn_Read_Click;
            // 
            // groupBox1
            // 
            groupBox1.Controls.Add(rbFile_C);
            groupBox1.Location = new Point(12, 87);
            groupBox1.Name = "groupBox1";
            groupBox1.Size = new Size(326, 55);
            groupBox1.TabIndex = 20;
            groupBox1.TabStop = false;
            groupBox1.Text = "File";
            // 
            // rbFile_C
            // 
            rbFile_C.AutoSize = true;
            rbFile_C.Checked = true;
            rbFile_C.Location = new Point(6, 22);
            rbFile_C.Name = "rbFile_C";
            rbFile_C.Size = new Size(95, 19);
            rbFile_C.TabIndex = 0;
            rbFile_C.TabStop = true;
            rbFile_C.Text = "C application";
            rbFile_C.UseVisualStyleBackColor = true;
            // 
            // frmMain
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(402, 294);
            ControlBox = false;
            Controls.Add(groupBox1);
            Controls.Add(btn_Read);
            Controls.Add(btn_Exit);
            Controls.Add(lb_Status);
            Controls.Add(label5);
            Controls.Add(lb_Data);
            Controls.Add(lb_Address);
            Controls.Add(lb_Page);
            Controls.Add(label4);
            Controls.Add(label3);
            Controls.Add(label1);
            Controls.Add(btn_SelectFile);
            Controls.Add(progressBar1);
            Controls.Add(btn_Program);
            Controls.Add(label2);
            Controls.Add(cbo_Ports);
            FormBorderStyle = FormBorderStyle.Fixed3D;
            MaximizeBox = false;
            Name = "frmMain";
            Text = "Programmer";
            Load += frmMain_Load;
            groupBox1.ResumeLayout(false);
            groupBox1.PerformLayout();
            ResumeLayout(false);
            PerformLayout();
        }

        #endregion

        private Label label2;
        private ComboBox cbo_Ports;
        private Button btn_Program;
        private ProgressBar progressBar1;
        private Button btn_SelectFile;
        private Label label1;
        private Label label3;
        private Label label4;
        private Label lb_Page;
        private Label lb_Address;
        private Label lb_Data;
        private Label lb_Status;
        private Label label5;
        private Button btn_Exit;
        private Button btn_Read;
        private GroupBox groupBox1;
        private RadioButton rbFile_C;
    }
}