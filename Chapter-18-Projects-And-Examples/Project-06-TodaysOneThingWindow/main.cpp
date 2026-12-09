
#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

public ref class OneThingForm : public Form
{
private:
    Label^ dateLabel;
    Label^ promptLabel;
    TextBox^ entryBox;
    Button^ lockButton;
    Label^ theThingLabel;
    Button^ changeButton;

public:
    OneThingForm()
    {
        Text = "Today's One Thing";
        ClientSize = System::Drawing::Size(440, 300);
        BackColor = Color::FromArgb(250, 250, 245);
        FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        MaximizeBox = false;

        dateLabel = gcnew Label();
        dateLabel->Text = DateTime::Today.ToString("dddd, MMMM d, yyyy");
        dateLabel->Font = gcnew System::Drawing::Font("Segoe UI", 9);
        dateLabel->ForeColor = Color::FromArgb(130, 130, 130);
        dateLabel->Location = Point(20, 14);
        dateLabel->Size = System::Drawing::Size(400, 20);
        dateLabel->TextAlign = ContentAlignment::MiddleCenter;

        promptLabel = gcnew Label();
        promptLabel->Text = "What is the ONE thing that would make today a win?";
        promptLabel->Font = gcnew System::Drawing::Font("Segoe UI", 10);
        promptLabel->ForeColor = Color::FromArgb(70, 70, 90);
        promptLabel->Location = Point(20, 48);
        promptLabel->Size = System::Drawing::Size(400, 24);
        promptLabel->TextAlign = ContentAlignment::MiddleCenter;

        entryBox = gcnew TextBox();
        entryBox->Font = gcnew System::Drawing::Font("Segoe UI", 12);
        entryBox->Location = Point(20, 80);
        entryBox->Size = System::Drawing::Size(400, 30);

        lockButton = gcnew Button();
        lockButton->Text = "Lock It In";
        lockButton->Location = Point(140, 122);
        lockButton->Size = System::Drawing::Size(160, 38);
        lockButton->Click += gcnew EventHandler(this, &OneThingForm::LockButton_Click);

        theThingLabel = gcnew Label();
        theThingLabel->Text = "";
        theThingLabel->Font = gcnew System::Drawing::Font("Segoe UI", 20, FontStyle::Bold);
        theThingLabel->ForeColor = Color::FromArgb(40, 60, 110);
        theThingLabel->Location = Point(20, 175);
        theThingLabel->Size = System::Drawing::Size(400, 75);
        theThingLabel->TextAlign = ContentAlignment::MiddleCenter;

        changeButton = gcnew Button();
        changeButton->Text = "Change It";
        changeButton->Location = Point(160, 255);
        changeButton->Size = System::Drawing::Size(120, 30);
        changeButton->Visible = false;
        changeButton->Click += gcnew EventHandler(this, &OneThingForm::ChangeButton_Click);

        Controls->Add(dateLabel);
        Controls->Add(promptLabel);
        Controls->Add(entryBox);
        Controls->Add(lockButton);
        Controls->Add(theThingLabel);
        Controls->Add(changeButton);
    }

private:
    // Takes whatever is typed and puts it on display
    void LockButton_Click(Object^ sender, EventArgs^ e)
    {
        String^ wish = entryBox->Text->Trim();

        if (wish->Length == 0) {
            promptLabel->Text = "Type something first - anything counts.";
            promptLabel->ForeColor = Color::FromArgb(170, 60, 60);
            entryBox->Focus();
            return;
        }

        theThingLabel->Text = wish;
        promptLabel->Text = "Today, this is the win:";
        promptLabel->ForeColor = Color::FromArgb(70, 70, 90);
        entryBox->Visible = false;
        lockButton->Visible = false;
        changeButton->Visible = true;
    }

    // Puts the form back the way it started, keeping the old text
    void ChangeButton_Click(Object^ sender, EventArgs^ e)
    {
        promptLabel->Text = "What is the ONE thing that would make today a win?";
        promptLabel->ForeColor = Color::FromArgb(70, 70, 90);
        entryBox->Text = theThingLabel->Text;
        theThingLabel->Text = "";
        entryBox->Visible = true;
        lockButton->Visible = true;
        changeButton->Visible = false;
        entryBox->Focus();
    }
};

[STAThread]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew OneThingForm());
    return 0;
}
