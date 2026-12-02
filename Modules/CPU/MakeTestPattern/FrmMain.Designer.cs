namespace MakeTestPattern
{
    partial class FrmMain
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
            btn_FromTable = new Button();
            groupBox2 = new GroupBox();
            groupBox2.SuspendLayout();
            SuspendLayout();
            // 
            // btn_FromTable
            // 
            btn_FromTable.Location = new Point(16, 22);
            btn_FromTable.Name = "btn_FromTable";
            btn_FromTable.Size = new Size(136, 43);
            btn_FromTable.TabIndex = 7;
            btn_FromTable.Text = "FromTable";
            btn_FromTable.UseVisualStyleBackColor = true;
            btn_FromTable.Click += btn_FromTable_Click;
            // 
            // groupBox2
            // 
            groupBox2.Controls.Add(btn_FromTable);
            groupBox2.Location = new Point(12, 12);
            groupBox2.Name = "groupBox2";
            groupBox2.Size = new Size(463, 71);
            groupBox2.TabIndex = 9;
            groupBox2.TabStop = false;
            groupBox2.Text = "Table Driven";
            // 
            // FrmMain
            // 
            AutoScaleDimensions = new SizeF(7F, 15F);
            AutoScaleMode = AutoScaleMode.Font;
            ClientSize = new Size(487, 96);
            Controls.Add(groupBox2);
            Name = "FrmMain";
            Text = "Form1";
            groupBox2.ResumeLayout(false);
            ResumeLayout(false);
        }

        #endregion
        private Button btn_FromTable;
        private GroupBox groupBox2;
    }
}
