// My ADHD Dashboard - Project 10, the capstone.
//
// Fifteen tools is fifteen things to remember you own. This puts three
// of them behind one window with tabs - and every line of the actual
// thinking lives in dashboard.h and dashboard.cpp, not here.

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

#include "dashboard.h"

#include <string>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

public ref class DashboardForm : public Form
{
private:
    adhd::Dashboard* engine;

    TabControl^ tabs;

    TextBox^ taskBox;
    NumericUpDown^ taskPriority;
    ListBox^ taskList;

    NumericUpDown^ energyBox;
    NumericUpDown^ moodBox;
    ListBox^ moodList;

    TextBox^ winBox;
    ListBox^ winList;

    Label^ statusLabel;
    String^ savePath;

public:
    DashboardForm()
    {
        engine = new adhd::Dashboard();
        savePath = "adhd-dashboard.txt";

        Text = "My ADHD Dashboard";
        ClientSize = System::Drawing::Size(520, 460);
        BackColor = Color::FromArgb(250, 250, 245);

        tabs = gcnew TabControl();
        tabs->Location = Point(15, 15);
        tabs->Size = System::Drawing::Size(490, 350);

        tabs->TabPages->Add(BuildTaskTab());
        tabs->TabPages->Add(BuildMoodTab());
        tabs->TabPages->Add(BuildWinTab());

        Button^ saveButton = gcnew Button();
        saveButton->Text = "Save All";
        saveButton->Location = Point(15, 375);
        saveButton->Size = System::Drawing::Size(120, 32);
        saveButton->Click += gcnew EventHandler(this, &DashboardForm::Save_Click);

        Button^ loadButton = gcnew Button();
        loadButton->Text = "Load All";
        loadButton->Location = Point(145, 375);
        loadButton->Size = System::Drawing::Size(120, 32);
        loadButton->Click += gcnew EventHandler(this, &DashboardForm::Load_Click);

        statusLabel = gcnew Label();
        statusLabel->Text = "Nothing logged yet.";
        statusLabel->Location = Point(15, 418);
        statusLabel->Size = System::Drawing::Size(490, 24);

        Controls->Add(tabs);
        Controls->Add(saveButton);
        Controls->Add(loadButton);
        Controls->Add(statusLabel);

        Refill();
    }

    ~DashboardForm()
    {
        delete engine;
    }

private:
    TabPage^ BuildTaskTab()
    {
        TabPage^ page = gcnew TabPage("Tasks");
        page->BackColor = Color::White;

        taskBox = gcnew TextBox();
        taskBox->Location = Point(15, 15);
        taskBox->Size = System::Drawing::Size(280, 26);

        taskPriority = gcnew NumericUpDown();
        taskPriority->Location = Point(305, 15);
        taskPriority->Size = System::Drawing::Size(50, 26);
        taskPriority->Minimum = 1;
        taskPriority->Maximum = 5;
        taskPriority->Value = 3;

        Button^ add = gcnew Button();
        add->Text = "Add Task";
        add->Location = Point(365, 13);
        add->Size = System::Drawing::Size(100, 30);
        add->Click += gcnew EventHandler(this, &DashboardForm::AddTask_Click);

        taskList = gcnew ListBox();
        taskList->Location = Point(15, 55);
        taskList->Size = System::Drawing::Size(450, 250);
        taskList->Font = gcnew System::Drawing::Font("Consolas", 9);

        page->Controls->Add(taskBox);
        page->Controls->Add(taskPriority);
        page->Controls->Add(add);
        page->Controls->Add(taskList);
        return page;
    }

    TabPage^ BuildMoodTab()
    {
        TabPage^ page = gcnew TabPage("Energy");
        page->BackColor = Color::White;

        Label^ energyPrompt = gcnew Label();
        energyPrompt->Text = "Energy";
        energyPrompt->Location = Point(15, 18);
        energyPrompt->Size = System::Drawing::Size(55, 22);

        energyBox = gcnew NumericUpDown();
        energyBox->Location = Point(75, 15);
        energyBox->Size = System::Drawing::Size(55, 26);
        energyBox->Minimum = 1;
        energyBox->Maximum = 10;
        energyBox->Value = 5;

        Label^ moodPrompt = gcnew Label();
        moodPrompt->Text = "Mood";
        moodPrompt->Location = Point(150, 18);
        moodPrompt->Size = System::Drawing::Size(45, 22);

        moodBox = gcnew NumericUpDown();
        moodBox->Location = Point(200, 15);
        moodBox->Size = System::Drawing::Size(55, 26);
        moodBox->Minimum = 1;
        moodBox->Maximum = 10;
        moodBox->Value = 5;

        Button^ add = gcnew Button();
        add->Text = "Log Reading";
        add->Location = Point(365, 13);
        add->Size = System::Drawing::Size(100, 30);
        add->Click += gcnew EventHandler(this, &DashboardForm::AddMood_Click);

        moodList = gcnew ListBox();
        moodList->Location = Point(15, 55);
        moodList->Size = System::Drawing::Size(450, 250);
        moodList->Font = gcnew System::Drawing::Font("Consolas", 9);

        page->Controls->Add(energyPrompt);
        page->Controls->Add(energyBox);
        page->Controls->Add(moodPrompt);
        page->Controls->Add(moodBox);
        page->Controls->Add(add);
        page->Controls->Add(moodList);
        return page;
    }

    TabPage^ BuildWinTab()
    {
        TabPage^ page = gcnew TabPage("Wins");
        page->BackColor = Color::White;

        winBox = gcnew TextBox();
        winBox->Location = Point(15, 15);
        winBox->Size = System::Drawing::Size(340, 26);

        Button^ add = gcnew Button();
        add->Text = "Add Win";
        add->Location = Point(365, 13);
        add->Size = System::Drawing::Size(100, 30);
        add->Click += gcnew EventHandler(this, &DashboardForm::AddWin_Click);

        winList = gcnew ListBox();
        winList->Location = Point(15, 55);
        winList->Size = System::Drawing::Size(450, 250);
        winList->Font = gcnew System::Drawing::Font("Consolas", 9);

        page->Controls->Add(winBox);
        page->Controls->Add(add);
        page->Controls->Add(winList);
        return page;
    }

    // One helper fills any list from any kind, because the engine
    // already knows how to describe each one.
    void FillList(ListBox^ target, const std::string& kind)
    {
        target->Items->Clear();

        std::vector<std::string> rows = engine->describeKind(kind);

        for (const std::string& row : rows) {
            target->Items->Add(msclr::interop::marshal_as<String^>(row));
        }
    }

    void Refill()
    {
        FillList(taskList, "task");
        FillList(moodList, "mood");
        FillList(winList, "win");

        if (engine->size() == 0) {
            statusLabel->Text = "Nothing logged yet.";
            return;
        }

        statusLabel->Text = String::Format(
            "{0} tasks, {1} readings, {2} wins. Average energy {3:F1}.",
            engine->countOf("task"), engine->countOf("mood"),
            engine->countOf("win"), engine->averageEnergy());
    }

    String^ Today()
    {
        return DateTime::Today.ToString("yyyy-MM-dd");
    }

    void AddTask_Click(Object^ sender, EventArgs^ e)
    {
        String^ typed = taskBox->Text->Trim();

        if (typed->Length == 0) {
            statusLabel->Text = "Type a task first.";
            return;
        }

        engine->addTask(
            msclr::interop::marshal_as<std::string>(Today()),
            msclr::interop::marshal_as<std::string>(typed),
            static_cast<int>(taskPriority->Value));

        taskBox->Clear();
        Refill();
    }

    void AddMood_Click(Object^ sender, EventArgs^ e)
    {
        engine->addMood(
            msclr::interop::marshal_as<std::string>(Today()),
            static_cast<int>(energyBox->Value),
            static_cast<int>(moodBox->Value));

        Refill();
    }

    void AddWin_Click(Object^ sender, EventArgs^ e)
    {
        String^ typed = winBox->Text->Trim();

        if (typed->Length == 0) {
            statusLabel->Text = "Even a small one counts. Type something.";
            return;
        }

        engine->addWin(
            msclr::interop::marshal_as<std::string>(Today()),
            msclr::interop::marshal_as<std::string>(typed));

        winBox->Clear();
        Refill();
    }

    void Save_Click(Object^ sender, EventArgs^ e)
    {
        // A managed FIELD cannot bind to marshal_as's String^ const&
        // parameter. Copying it into a local first is the whole fix.
        String^ where = savePath;
        std::string path = msclr::interop::marshal_as<std::string>(where);

        if (engine->save(path)) {
            statusLabel->Text = "Saved everything to one file.";
        } else {
            statusLabel->Text = "Could not write the file.";
        }
    }

    void Load_Click(Object^ sender, EventArgs^ e)
    {
        // A managed FIELD cannot bind to marshal_as's String^ const&
        // parameter. Copying it into a local first is the whole fix.
        String^ where = savePath;
        std::string path = msclr::interop::marshal_as<std::string>(where);

        if (!engine->load(path)) {
            statusLabel->Text = "No saved dashboard found yet.";
            return;
        }

        Refill();
    }
};

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew DashboardForm());
    return 0;
}
