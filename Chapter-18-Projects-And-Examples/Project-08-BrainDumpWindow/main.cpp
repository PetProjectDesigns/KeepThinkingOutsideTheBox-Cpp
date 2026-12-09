// Brain Dump Board, in a window - Project 08
//
// Somewhere to put everything that is rattling around, so you can
// stop holding it. Type, press Add, and it leaves your head and
// lands on the list.

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

public ref class BrainDumpForm : public Form
{
private:
    TextBox^ entryBox;
    Button^ addButton;
    Button^ removeButton;
    Button^ clearButton;
    ListBox^ list;
    Label^ countLabel;

public:
    BrainDumpForm()
    {
        Text = "Brain Dump Board";
        ClientSize = System::Drawing::Size(460, 400);
        BackColor = Color::FromArgb(250, 250, 245);

        Label^ prompt = gcnew Label();
        prompt->Text = "What is rattling around? One thing per line.";
        prompt->Location = Point(20, 16);
        prompt->Size = System::Drawing::Size(420, 22);

        entryBox = gcnew TextBox();
        entryBox->Multiline = true;
        entryBox->Location = Point(20, 42);
        entryBox->Size = System::Drawing::Size(420, 70);
        entryBox->ScrollBars = ScrollBars::Vertical;

        addButton = gcnew Button();
        addButton->Text = "Add To Board";
        addButton->Location = Point(20, 122);
        addButton->Size = System::Drawing::Size(140, 34);
        addButton->Click += gcnew EventHandler(this, &BrainDumpForm::Add_Click);

        removeButton = gcnew Button();
        removeButton->Text = "Remove Selected";
        removeButton->Location = Point(170, 122);
        removeButton->Size = System::Drawing::Size(140, 34);
        removeButton->Click += gcnew EventHandler(this, &BrainDumpForm::Remove_Click);

        clearButton = gcnew Button();
        clearButton->Text = "Clear All";
        clearButton->Location = Point(320, 122);
        clearButton->Size = System::Drawing::Size(120, 34);
        clearButton->Click += gcnew EventHandler(this, &BrainDumpForm::Clear_Click);

        list = gcnew ListBox();
        list->Location = Point(20, 170);
        list->Size = System::Drawing::Size(420, 190);
        list->Font = gcnew System::Drawing::Font("Segoe UI", 10);

        countLabel = gcnew Label();
        countLabel->Text = "Nothing on the board yet.";
        countLabel->Location = Point(20, 368);
        countLabel->Size = System::Drawing::Size(420, 22);

        Controls->Add(prompt);
        Controls->Add(entryBox);
        Controls->Add(addButton);
        Controls->Add(removeButton);
        Controls->Add(clearButton);
        Controls->Add(list);
        Controls->Add(countLabel);
    }

private:
    void UpdateCount()
    {
        if (list->Items->Count == 0) {
            countLabel->Text = "Nothing on the board yet.";
        } else {
            countLabel->Text = list->Items->Count
                + " thing(s) out of your head.";
        }
    }

    // A multiline TextBox hands back every line in Lines, so one
    // press can empty a whole paragraph onto the board.
    void Add_Click(Object^ sender, EventArgs^ e)
    {
        array<String^>^ lines = entryBox->Lines;
        int added = 0;

        for (int i = 0; i < lines->Length; i++) {
            String^ line = lines[i]->Trim();

            if (line->Length > 0) {
                list->Items->Add(line);
                added++;
            }
        }

        if (added == 0) {
            countLabel->Text = "Type something first - anything counts.";
            entryBox->Focus();
            return;
        }

        entryBox->Clear();
        entryBox->Focus();
        UpdateCount();
    }

    void Remove_Click(Object^ sender, EventArgs^ e)
    {
        if (list->SelectedIndex < 0) {
            countLabel->Text = "Pick something in the list first.";
            return;
        }

        list->Items->RemoveAt(list->SelectedIndex);
        UpdateCount();
    }

    void Clear_Click(Object^ sender, EventArgs^ e)
    {
        list->Items->Clear();
        UpdateCount();
    }
};

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew BrainDumpForm());
    return 0;
}
