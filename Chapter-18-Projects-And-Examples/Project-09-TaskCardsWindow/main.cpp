// Priority Task Cards, in a window - Project 09
//
// THE REUSE MILESTONE. The whole program lives in task.h and task.cpp,
// which are ordinary C++. This file is only the face: it collects
// input, hands it to the engine, and shows what comes back.

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

#include "task.h"

#include <string>
#include <sstream>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

public ref class TaskCardsForm : public Form
{
private:
    // A POINTER, not a direct member. A ref class cannot hold a
    // native object directly - that is error C4368.
    TaskList* engine;

    TextBox^ nameBox;
    NumericUpDown^ priorityBox;
    Button^ addButton;
    Button^ doneButton;
    Button^ removeButton;
    Button^ sortButton;
    ListBox^ list;
    Label^ summaryLabel;

public:
    TaskCardsForm()
    {
        engine = new TaskList();

        Text = "Priority Task Cards";
        ClientSize = System::Drawing::Size(480, 420);
        BackColor = Color::FromArgb(250, 250, 245);

        Label^ prompt = gcnew Label();
        prompt->Text = "Task";
        prompt->Location = Point(20, 20);
        prompt->Size = System::Drawing::Size(50, 22);

        nameBox = gcnew TextBox();
        nameBox->Location = Point(70, 17);
        nameBox->Size = System::Drawing::Size(270, 26);

        Label^ priorityPrompt = gcnew Label();
        priorityPrompt->Text = "Priority";
        priorityPrompt->Location = Point(352, 20);
        priorityPrompt->Size = System::Drawing::Size(55, 22);

        priorityBox = gcnew NumericUpDown();
        priorityBox->Location = Point(410, 17);
        priorityBox->Size = System::Drawing::Size(50, 26);
        priorityBox->Minimum = 1;
        priorityBox->Maximum = 5;
        priorityBox->Value = 3;

        addButton = gcnew Button();
        addButton->Text = "Add Card";
        addButton->Location = Point(20, 55);
        addButton->Size = System::Drawing::Size(105, 34);
        addButton->Click += gcnew EventHandler(this, &TaskCardsForm::Add_Click);

        doneButton = gcnew Button();
        doneButton->Text = "Toggle Done";
        doneButton->Location = Point(135, 55);
        doneButton->Size = System::Drawing::Size(105, 34);
        doneButton->Click += gcnew EventHandler(this, &TaskCardsForm::Done_Click);

        removeButton = gcnew Button();
        removeButton->Text = "Remove";
        removeButton->Location = Point(250, 55);
        removeButton->Size = System::Drawing::Size(105, 34);
        removeButton->Click += gcnew EventHandler(this, &TaskCardsForm::Remove_Click);

        sortButton = gcnew Button();
        sortButton->Text = "Sort";
        sortButton->Location = Point(365, 55);
        sortButton->Size = System::Drawing::Size(95, 34);
        sortButton->Click += gcnew EventHandler(this, &TaskCardsForm::Sort_Click);

        list = gcnew ListBox();
        list->Location = Point(20, 105);
        list->Size = System::Drawing::Size(440, 265);
        list->Font = gcnew System::Drawing::Font("Consolas", 10);

        summaryLabel = gcnew Label();
        summaryLabel->Text = "No cards yet.";
        summaryLabel->Location = Point(20, 380);
        summaryLabel->Size = System::Drawing::Size(440, 24);

        Controls->Add(prompt);
        Controls->Add(nameBox);
        Controls->Add(priorityPrompt);
        Controls->Add(priorityBox);
        Controls->Add(addButton);
        Controls->Add(doneButton);
        Controls->Add(removeButton);
        Controls->Add(sortButton);
        Controls->Add(list);
        Controls->Add(summaryLabel);

        Refill();
    }

    // The destructor of a ref class becomes Dispose. A native object
    // held by pointer is deleted here.
    ~TaskCardsForm()
    {
        delete engine;
    }

private:
    // The only place the engine's data becomes screen text.
    void Refill()
    {
        int keep = list->SelectedIndex;

        list->Items->Clear();

        for (int i = 0; i < engine->size(); i++) {
            const Task& task = engine->at(i);

            std::ostringstream row;
            row << (task.done ? "[x] " : "[ ] ");

            for (int star = 0; star < task.priority; star++) {
                row << "*";
            }

            for (int pad = task.priority; pad < 6; pad++) {
                row << " ";
            }

            row << task.name;

            list->Items->Add(
                msclr::interop::marshal_as<String^>(row.str()));
        }

        if (engine->size() == 0) {
            summaryLabel->Text = "No cards yet.";
        } else {
            summaryLabel->Text = engine->remaining() + " of "
                + engine->size() + " still to do.";
        }

        if (keep >= 0 && keep < list->Items->Count) {
            list->SelectedIndex = keep;
        }
    }

    void Add_Click(Object^ sender, EventArgs^ e)
    {
        String^ typed = nameBox->Text->Trim();

        if (typed->Length == 0) {
            summaryLabel->Text = "Type a task first - anything counts.";
            nameBox->Focus();
            return;
        }

        // Crossing the bridge, then the engine does the rest.
        std::string name = msclr::interop::marshal_as<std::string>(typed);
        engine->add(name, static_cast<int>(priorityBox->Value));

        nameBox->Clear();
        nameBox->Focus();
        Refill();
    }

    void Done_Click(Object^ sender, EventArgs^ e)
    {
        if (!engine->toggle(list->SelectedIndex)) {
            summaryLabel->Text = "Pick a card in the list first.";
            return;
        }

        Refill();
    }

    void Remove_Click(Object^ sender, EventArgs^ e)
    {
        if (!engine->remove(list->SelectedIndex)) {
            summaryLabel->Text = "Pick a card in the list first.";
            return;
        }

        Refill();
    }

    void Sort_Click(Object^ sender, EventArgs^ e)
    {
        engine->sortByUrgency();
        Refill();
    }
};

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew TaskCardsForm());
    return 0;
}
