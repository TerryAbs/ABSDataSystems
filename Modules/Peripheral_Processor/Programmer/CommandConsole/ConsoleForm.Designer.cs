#nullable enable

namespace PeripheralProgrammerConsole;

partial class ConsoleForm
{
    private System.ComponentModel.IContainer? components;
    private ComboBox _ports = null!;
    private Button _connect = null!;
    private ListBox _commands = null!;
    private TextBox _arguments = null!;
    private Label _help = null!;
    private CheckBox _pause = null!;
    private Button _send = null!;
    private Button _resume = null!;
    private Button _cancel = null!;
    private RichTextBox _log = null!;
    private SplitContainer _mainSplit = null!;
    private SplitContainer _rightSplit = null!;
    private RadioButton[] _pageRadios = [];
    private RadioButton[] _addressRadios = [];
    private RadioButton[] _dataRadios = [];

    protected override void Dispose(bool disposing)
    {
        if (disposing) components?.Dispose();
        base.Dispose(disposing);
    }

    private void InitializeComponent()
    {
        components = new System.ComponentModel.Container();
        _ports = new ComboBox();
        _connect = new Button();
        _commands = new ListBox();
        _arguments = new TextBox();
        _help = new Label();
        _pause = new CheckBox();
        _send = new Button();
        _resume = new Button();
        _cancel = new Button();
        _log = new RichTextBox();
        _mainSplit = new SplitContainer();
        _rightSplit = new SplitContainer();
        var connectionGroup = new GroupBox();
        var commandsGroup = new GroupBox();
        var commandGroup = new GroupBox();
        var resultsGroup = new GroupBox();
        var busPreviewGroup = new GroupBox();
        var pageGroup = new GroupBox();
        var addressGroup = new GroupBox();
        var dataGroup = new GroupBox();
        var portLabel = new Label();
        var argumentLabel = new Label();
        var buttons = new FlowLayoutPanel();
        ((System.ComponentModel.ISupportInitialize)_mainSplit).BeginInit();
        _mainSplit.Panel1.SuspendLayout();
        _mainSplit.Panel2.SuspendLayout();
        _mainSplit.SuspendLayout();
        ((System.ComponentModel.ISupportInitialize)_rightSplit).BeginInit();
        _rightSplit.Panel1.SuspendLayout();
        _rightSplit.Panel2.SuspendLayout();
        _rightSplit.SuspendLayout();
        SuspendLayout();

        // Connection row at the top of the form.
        connectionGroup.Text = "Peripheral Programmer Connection";
        connectionGroup.Location = new Point(12, 8);
        connectionGroup.Size = new Size(1576, 58);
        connectionGroup.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
        portLabel.AutoSize = true;
        portLabel.Location = new Point(12, 25);
        portLabel.Text = "Serial port:";
        _ports.DropDownStyle = ComboBoxStyle.DropDownList;
        _ports.Location = new Point(82, 21);
        _ports.Size = new Size(130, 23);
        _connect.Location = new Point(222, 20);
        _connect.Size = new Size(100, 26);
        _connect.Text = "Connect";
        _connect.UseVisualStyleBackColor = true;
        connectionGroup.Controls.Add(portLabel);
        connectionGroup.Controls.Add(_ports);
        connectionGroup.Controls.Add(_connect);

        // Traditional left-side command list and right-side command editor.
        _mainSplit.Anchor = AnchorStyles.Top | AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
        _mainSplit.Location = new Point(12, 74);
        _mainSplit.Size = new Size(1576, 502);
        _mainSplit.SplitterDistance = 240;
        _mainSplit.Panel1MinSize = 180;
        _mainSplit.Panel2MinSize = 500;
        commandsGroup.Dock = DockStyle.Fill;
        commandsGroup.Text = "Command List";
        commandsGroup.Padding = new Padding(8);
        _commands.Dock = DockStyle.Fill;
        _commands.IntegralHeight = false;
        _commands.HorizontalScrollbar = true;
        commandsGroup.Controls.Add(_commands);
        _mainSplit.Panel1.Controls.Add(commandsGroup);

        _rightSplit.Dock = DockStyle.Fill;
        _rightSplit.Orientation = Orientation.Horizontal;
        // Give the designer-created split container a valid initial height before
        // assigning the divider distance; its parent has not laid out yet here.
        _rightSplit.Size = new Size(800, 600);
        _rightSplit.SplitterDistance = 300;
        _rightSplit.Panel1MinSize = 200;
        _rightSplit.Panel2MinSize = 160;
        _mainSplit.Panel2.Controls.Add(_rightSplit);

        commandGroup.Dock = DockStyle.Fill;
        commandGroup.Text = "Selected Command";
        argumentLabel.AutoSize = true;
        argumentLabel.Location = new Point(14, 29);
        argumentLabel.Text = "Arguments:";
        _arguments.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
        _arguments.Location = new Point(92, 25);
        _arguments.Size = new Size(680, 23);
        _help.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
        _help.Location = new Point(16, 58);
        _help.Size = new Size(760, 118);
        _help.AutoEllipsis = false;
        _help.Text = "Select a command to see its argument format.";
        _pause.AutoSize = true;
        _pause.Anchor = AnchorStyles.Top | AnchorStyles.Left | AnchorStyles.Right;
        _pause.Location = new Point(16, 183);
        _pause.Size = new Size(760, 19);
        _pause.Text = "Pause after sending so I can process a debugger breakpoint before collecting the reply";
        _send.Location = new Point(3, 3);
        _send.Size = new Size(115, 30);
        _send.Text = "Set Command";
        _send.UseVisualStyleBackColor = true;
        _resume.Enabled = false;
        _resume.Size = new Size(145, 30);
        _resume.Text = "Resume reply wait";
        _resume.UseVisualStyleBackColor = true;
        _cancel.Enabled = false;
        _cancel.Size = new Size(175, 30);
        _cancel.Text = "Cancel pending command";
        _cancel.UseVisualStyleBackColor = true;
        buttons.AutoSize = true;
        buttons.Location = new Point(12, 214);
        buttons.Size = new Size(450, 38);
        buttons.Controls.Add(_send);
        buttons.Controls.Add(_resume);
        buttons.Controls.Add(_cancel);
        commandGroup.Controls.Add(argumentLabel);
        commandGroup.Controls.Add(_arguments);
        commandGroup.Controls.Add(_help);
        commandGroup.Controls.Add(_pause);
        commandGroup.Controls.Add(buttons);
        _rightSplit.Panel1.Controls.Add(commandGroup);

        resultsGroup.Dock = DockStyle.Fill;
        resultsGroup.Text = "Results";
        resultsGroup.Padding = new Padding(8);
        _log.Dock = DockStyle.Fill;
        _log.ReadOnly = true;
        _log.WordWrap = false;
        _log.DetectUrls = false;
        _log.Font = new Font("Consolas", 10F);
        _log.ScrollBars = RichTextBoxScrollBars.Both;
        resultsGroup.Controls.Add(_log);
        _rightSplit.Panel2.Controls.Add(resultsGroup);

        // Compact bit-by-bit bus preview along the bottom edge of the window.
        busPreviewGroup.Anchor = AnchorStyles.Bottom | AnchorStyles.Left | AnchorStyles.Right;
        busPreviewGroup.Location = new Point(12, 590);
        busPreviewGroup.Size = new Size(1576, 134);
        busPreviewGroup.Text = "Bus Preview (filled = High/true, blank = Low/false)";
        pageGroup.Location = new Point(8, 20);
        pageGroup.Size = new Size(220, 105);
        pageGroup.Text = "Page";
        addressGroup.Location = new Point(238, 20);
        addressGroup.Size = new Size(800, 105);
        addressGroup.Text = "Address";
        dataGroup.Location = new Point(1048, 20);
        dataGroup.Size = new Size(520, 105);
        dataGroup.Text = "Data";
        _pageRadios = AddBitRadios(pageGroup, ["P3", "P2", "P1", "P0"]);
        _addressRadios = AddBitRadios(addressGroup, ["A15", "A14", "A13", "A12", "A11", "A10", "A9", "A8", "A7", "A6", "A5", "A4", "A3", "A2", "A1", "A0"]);
        _dataRadios = AddBitRadios(dataGroup, ["D7", "D6", "D5", "D4", "D3", "D2", "D1", "D0"]);
        busPreviewGroup.Controls.Add(pageGroup);
        busPreviewGroup.Controls.Add(addressGroup);
        busPreviewGroup.Controls.Add(dataGroup);

        AutoScaleDimensions = new SizeF(7F, 15F);
        AutoScaleMode = AutoScaleMode.Font;
        ClientSize = new Size(1600, 736);
        Controls.Add(busPreviewGroup);
        Controls.Add(_mainSplit);
        Controls.Add(connectionGroup);
        MinimumSize = new Size(1616, 680);
        Name = "ConsoleForm";
        StartPosition = FormStartPosition.CenterScreen;
        Text = "Peripheral Programmer Command Console";
        _mainSplit.Panel1.ResumeLayout(false);
        _mainSplit.Panel2.ResumeLayout(false);
        ((System.ComponentModel.ISupportInitialize)_mainSplit).EndInit();
        _mainSplit.ResumeLayout(false);
        _rightSplit.Panel1.ResumeLayout(false);
        _rightSplit.Panel2.ResumeLayout(false);
        ((System.ComponentModel.ISupportInitialize)_rightSplit).EndInit();
        _rightSplit.ResumeLayout(false);
        ResumeLayout(false);
    }

    private static RadioButton[] AddBitRadios(GroupBox parent, string[] bitNames)
    {
        var strip = new FlowLayoutPanel
        {
            Dock = DockStyle.Fill,
            FlowDirection = FlowDirection.LeftToRight,
            WrapContents = false,
            AutoScroll = false,
            Padding = new Padding(4, 2, 0, 0)
        };
        var radios = new RadioButton[bitNames.Length];
        for (var i = 0; i < bitNames.Length; i++)
        {
            var bit = new Panel { Width = 46, Height = 48, Margin = new Padding(1, 0, 1, 0) };
            var label = new Label
            {
                Text = bitNames[i],
                TextAlign = ContentAlignment.MiddleCenter,
                Location = new Point(0, 0),
                Size = new Size(44, 18)
            };
            var radio = new RadioButton
            {
                Text = "",
                AutoCheck = false,
                Location = new Point(13, 21),
                Size = new Size(20, 20),
                TabStop = false
            };
            bit.Controls.Add(label);
            bit.Controls.Add(radio);
            strip.Controls.Add(bit);
            radios[i] = radio;
        }
        parent.Controls.Add(strip);
        return radios;
    }
}
