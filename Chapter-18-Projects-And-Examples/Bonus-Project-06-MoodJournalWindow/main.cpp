// Energy & Mood Journal, in a window - Bonus Project 06
//
// The first project that DRAWS. Everything so far has arranged
// ready-made controls; this one paints a trend chart itself, pixel by
// pixel, from the engine's numbers.

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

#include "journal.h"

#include <string>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

public ref class MoodJournalForm : public Form
{
private:
    Journal* engine;

    NumericUpDown^ energyBox;
    NumericUpDown^ moodBox;
    TextBox^ noteBox;
    Button^ addButton;
    Button^ saveButton;
    Button^ loadButton;
    Panel^ chart;
    ListBox^ list;
    Label^ summaryLabel;

    // Managed, so a test can point it somewhere harmless.
    String^ savePath;

public:
    MoodJournalForm()
    {
        engine = new Journal();
        savePath = "mood-journal.txt";

        Text = "Energy & Mood Journal";
        ClientSize = System::Drawing::Size(520, 520);
        BackColor = Color::FromArgb(250, 250, 245);

        Label^ energyPrompt = gcnew Label();
        energyPrompt->Text = "Energy 1-10";
        energyPrompt->Location = Point(20, 20);
        energyPrompt->Size = System::Drawing::Size(80, 22);

        energyBox = gcnew NumericUpDown();
        energyBox->Location = Point(105, 17);
        energyBox->Size = System::Drawing::Size(55, 26);
        energyBox->Minimum = 1;
        energyBox->Maximum = 10;
        energyBox->Value = 5;

        Label^ moodPrompt = gcnew Label();
        moodPrompt->Text = "Mood 1-10";
        moodPrompt->Location = Point(180, 20);
        moodPrompt->Size = System::Drawing::Size(70, 22);

        moodBox = gcnew NumericUpDown();
        moodBox->Location = Point(255, 17);
        moodBox->Size = System::Drawing::Size(55, 26);
        moodBox->Minimum = 1;
        moodBox->Maximum = 10;
        moodBox->Value = 5;

        noteBox = gcnew TextBox();
        noteBox->Location = Point(20, 55);
        noteBox->Size = System::Drawing::Size(290, 26);

        addButton = gcnew Button();
        addButton->Text = "Log Today";
        addButton->Location = Point(330, 15);
        addButton->Size = System::Drawing::Size(170, 30);
        addButton->Click += gcnew EventHandler(this, &MoodJournalForm::Add_Click);

        saveButton = gcnew Button();
        saveButton->Text = "Save";
        saveButton->Location = Point(330, 53);
        saveButton->Size = System::Drawing::Size(80, 30);
        saveButton->Click += gcnew EventHandler(this, &MoodJournalForm::Save_Click);

        loadButton = gcnew Button();
        loadButton->Text = "Load";
        loadButton->Location = Point(420, 53);
        loadButton->Size = System::Drawing::Size(80, 30);
        loadButton->Click += gcnew EventHandler(this, &MoodJournalForm::Load_Click);

        // A Panel is a blank rectangle. Its Paint event is where the
        // drawing happens - see Step 4 in the chapter.
        chart = gcnew Panel();
        chart->Location = Point(20, 100);
        chart->Size = System::Drawing::Size(480, 200);
        chart->BackColor = Color::White;
        chart->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
        chart->Paint += gcnew PaintEventHandler(this, &MoodJournalForm::Chart_Paint);

        list = gcnew ListBox();
        list->Location = Point(20, 315);
        list->Size = System::Drawing::Size(480, 155);
        list->Font = gcnew System::Drawing::Font("Consolas", 9);

        summaryLabel = gcnew Label();
        summaryLabel->Text = "Nothing logged yet.";
        summaryLabel->Location = Point(20, 480);
        summaryLabel->Size = System::Drawing::Size(480, 24);

        Controls->Add(energyPrompt);
        Controls->Add(energyBox);
        Controls->Add(moodPrompt);
        Controls->Add(moodBox);
        Controls->Add(noteBox);
        Controls->Add(addButton);
        Controls->Add(saveButton);
        Controls->Add(loadButton);
        Controls->Add(chart);
        Controls->Add(list);
        Controls->Add(summaryLabel);

        Refill();
    }

    ~MoodJournalForm()
    {
        delete engine;
    }

private:
    void Refill()
    {
        list->Items->Clear();

        for (int i = 0; i < engine->size(); i++) {
            const MoodEntry& entry = engine->at(i);

            String^ row = String::Format("E{0,-3} M{1,-3} {2}  {3}",
                entry.energy, entry.mood,
                msclr::interop::marshal_as<String^>(entry.day),
                msclr::interop::marshal_as<String^>(entry.note));

            list->Items->Add(row);
        }

        if (engine->size() == 0) {
            summaryLabel->Text = "Nothing logged yet.";
        } else {
            summaryLabel->Text = String::Format(
                "{0} entries. Average energy {1:F1}, average mood {2:F1}.",
                engine->size(), engine->averageEnergy(),
                engine->averageMood());
        }

        // Asks Windows to repaint the panel. Never call the Paint
        // handler yourself - see Step 4.
        chart->Invalidate();
    }

    // Draws one line through the values a getter returns.
    void DrawSeries(Graphics^ g, Pen^ pen, bool energy, int width, int height)
    {
        int count = engine->size();

        if (count < 2) {
            return;
        }

        int top = 10;
        int bottom = height - 10;
        int scale = engine->peak();

        for (int i = 0; i < count - 1; i++) {
            int aValue = energy ? engine->at(i).energy : engine->at(i).mood;
            int bValue = energy ? engine->at(i + 1).energy
                                : engine->at(i + 1).mood;

            int x1 = 10 + i * (width - 20) / (count - 1);
            int x2 = 10 + (i + 1) * (width - 20) / (count - 1);
            int y1 = bottom - aValue * (bottom - top) / scale;
            int y2 = bottom - bValue * (bottom - top) / scale;

            g->DrawLine(pen, x1, y1, x2, y2);
        }
    }

    void Chart_Paint(Object^ sender, PaintEventArgs^ e)
    {
        Graphics^ g = e->Graphics;
        int width = chart->ClientSize.Width;
        int height = chart->ClientSize.Height;

        if (engine->size() < 2) {
            g->DrawString("Log two days and a trend appears here.",
                          gcnew System::Drawing::Font("Segoe UI", 10),
                          Brushes::Gray, 14.0f, 14.0f);
            return;
        }

        Pen^ energyPen = gcnew Pen(Color::FromArgb(40, 110, 200), 2.0f);
        Pen^ moodPen = gcnew Pen(Color::FromArgb(200, 90, 40), 2.0f);

        DrawSeries(g, energyPen, true, width, height);
        DrawSeries(g, moodPen, false, width, height);

        g->DrawString("energy", gcnew System::Drawing::Font("Segoe UI", 8),
                      gcnew SolidBrush(Color::FromArgb(40, 110, 200)),
                      14.0f, static_cast<float>(height - 24));
        g->DrawString("mood", gcnew System::Drawing::Font("Segoe UI", 8),
                      gcnew SolidBrush(Color::FromArgb(200, 90, 40)),
                      70.0f, static_cast<float>(height - 24));

        delete energyPen;
        delete moodPen;
    }

    void Add_Click(Object^ sender, EventArgs^ e)
    {
        String^ today = DateTime::Today.ToString("yyyy-MM-dd");

        std::string day = msclr::interop::marshal_as<std::string>(today);
        std::string note = msclr::interop::marshal_as<std::string>(
            noteBox->Text->Trim());

        if (!engine->add(day, static_cast<int>(energyBox->Value),
                         static_cast<int>(moodBox->Value), note)) {
            summaryLabel->Text = "Energy and mood must be 1 to 10.";
            return;
        }

        noteBox->Clear();
        Refill();
    }

    void Save_Click(Object^ sender, EventArgs^ e)
    {
        // A managed FIELD cannot bind to marshal_as's String^ const&
        // parameter. Copying it into a local first is the whole fix.
        String^ where = savePath;
        std::string path = msclr::interop::marshal_as<std::string>(where);

        if (engine->save(path)) {
            summaryLabel->Text = "Saved.";
        } else {
            summaryLabel->Text = "Could not write the file.";
        }
    }

    void Load_Click(Object^ sender, EventArgs^ e)
    {
        // A managed FIELD cannot bind to marshal_as's String^ const&
        // parameter. Copying it into a local first is the whole fix.
        String^ where = savePath;
        std::string path = msclr::interop::marshal_as<std::string>(where);

        if (!engine->load(path)) {
            summaryLabel->Text = "No saved journal found yet.";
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
    Application::Run(gcnew MoodJournalForm());
    return 0;
}
