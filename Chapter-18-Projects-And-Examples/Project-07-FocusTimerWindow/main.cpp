// Focus Session Timer, in a window - Project 07
//
// A console timer has to stop and sleep. A window
// cannot do that - it would freeze. Instead a Timer component ticks
// once a second and the window stays alive the whole time.

#using <System.dll>
#using <System.Drawing.dll>
#using <System.Windows.Forms.dll>

#include <string>
#include <sstream>
#include <iomanip>
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;

// Ordinary standard C++, exactly as you would write it in a console
// program. Nothing here knows a window exists.
static std::string formatClock(int totalSeconds)
{
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << minutes << ":"
        << std::setfill('0') << std::setw(2) << seconds;
    return out.str();
}

public ref class FocusTimerForm : public Form
{
private:
    TextBox^ minutesBox;
    Button^ startButton;
    Button^ pauseButton;
    Button^ resetButton;
    Label^ clockLabel;
    Label^ statusLabel;
    ProgressBar^ bar;
    System::Windows::Forms::Timer^ ticker;

    int totalSeconds;
    int remainingSeconds;

public:
    FocusTimerForm()
    {
        totalSeconds = 25 * 60;
        remainingSeconds = totalSeconds;

        Text = "Focus Session Timer";
        ClientSize = System::Drawing::Size(400, 260);
        FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
        MaximizeBox = false;
        BackColor = Color::FromArgb(250, 250, 245);

        Label^ prompt = gcnew Label();
        prompt->Text = "Focus for how many minutes?";
        prompt->Location = Point(20, 18);
        prompt->Size = System::Drawing::Size(220, 22);

        minutesBox = gcnew TextBox();
        minutesBox->Text = "25";
        minutesBox->Location = Point(250, 15);
        minutesBox->Size = System::Drawing::Size(60, 26);

        clockLabel = gcnew Label();
        clockLabel->Text = "25:00";
        clockLabel->Font = gcnew System::Drawing::Font("Segoe UI", 40, FontStyle::Bold);
        clockLabel->ForeColor = Color::FromArgb(40, 60, 110);
        clockLabel->Location = Point(20, 55);
        clockLabel->Size = System::Drawing::Size(360, 70);
        clockLabel->TextAlign = ContentAlignment::MiddleCenter;

        bar = gcnew ProgressBar();
        bar->Location = Point(20, 130);
        bar->Size = System::Drawing::Size(360, 20);
        bar->Minimum = 0;
        bar->Maximum = 100;
        bar->Value = 0;

        startButton = gcnew Button();
        startButton->Text = "Start";
        startButton->Location = Point(20, 165);
        startButton->Size = System::Drawing::Size(110, 36);
        startButton->Click += gcnew EventHandler(this, &FocusTimerForm::Start_Click);

        pauseButton = gcnew Button();
        pauseButton->Text = "Pause";
        pauseButton->Location = Point(145, 165);
        pauseButton->Size = System::Drawing::Size(110, 36);
        pauseButton->Enabled = false;
        pauseButton->Click += gcnew EventHandler(this, &FocusTimerForm::Pause_Click);

        resetButton = gcnew Button();
        resetButton->Text = "Reset";
        resetButton->Location = Point(270, 165);
        resetButton->Size = System::Drawing::Size(110, 36);
        resetButton->Click += gcnew EventHandler(this, &FocusTimerForm::Reset_Click);

        statusLabel = gcnew Label();
        statusLabel->Text = "Ready when you are.";
        statusLabel->Location = Point(20, 215);
        statusLabel->Size = System::Drawing::Size(360, 24);
        statusLabel->TextAlign = ContentAlignment::MiddleCenter;

        // The Timer is a component, not a control. It is never added
        // to Controls because there is nothing to draw.
        ticker = gcnew System::Windows::Forms::Timer();
        ticker->Interval = 1000;
        ticker->Tick += gcnew EventHandler(this, &FocusTimerForm::Ticker_Tick);

        Controls->Add(prompt);
        Controls->Add(minutesBox);
        Controls->Add(clockLabel);
        Controls->Add(bar);
        Controls->Add(startButton);
        Controls->Add(pauseButton);
        Controls->Add(resetButton);
        Controls->Add(statusLabel);
    }

private:
    // Crossing the bridge: the native helper returns std::string, and
    // marshal_as turns it into the String^ the Label needs.
    void Redraw()
    {
        std::string clock = formatClock(remainingSeconds);
        clockLabel->Text = msclr::interop::marshal_as<String^>(clock);

        int done = totalSeconds - remainingSeconds;
        bar->Value = totalSeconds > 0 ? done * 100 / totalSeconds : 0;
    }

    void Start_Click(Object^ sender, EventArgs^ e)
    {
        if (!ticker->Enabled) {
            int minutes = 0;

            if (!Int32::TryParse(minutesBox->Text, minutes)
                    || minutes < 1 || minutes > 120) {
                statusLabel->Text = "Give me a number of minutes from 1 to 120.";
                return;
            }

            // Only reset the clock when starting fresh, not resuming.
            if (remainingSeconds == 0 || remainingSeconds == totalSeconds) {
                totalSeconds = minutes * 60;
                remainingSeconds = totalSeconds;
            }
        }

        ticker->Start();
        startButton->Enabled = false;
        pauseButton->Enabled = true;
        minutesBox->Enabled = false;
        statusLabel->Text = "Running. One thing only.";
        Redraw();
    }

    void Pause_Click(Object^ sender, EventArgs^ e)
    {
        ticker->Stop();
        startButton->Enabled = true;
        startButton->Text = "Resume";
        pauseButton->Enabled = false;
        statusLabel->Text = "Paused. Nothing is lost.";
    }

    void Reset_Click(Object^ sender, EventArgs^ e)
    {
        ticker->Stop();
        remainingSeconds = totalSeconds;
        startButton->Enabled = true;
        startButton->Text = "Start";
        pauseButton->Enabled = false;
        minutesBox->Enabled = true;
        statusLabel->Text = "Ready when you are.";
        Redraw();
    }

    void Ticker_Tick(Object^ sender, EventArgs^ e)
    {
        if (remainingSeconds > 0) {
            remainingSeconds--;
        }

        Redraw();

        if (remainingSeconds == 0) {
            ticker->Stop();
            startButton->Enabled = true;
            startButton->Text = "Start";
            pauseButton->Enabled = false;
            minutesBox->Enabled = true;
            statusLabel->Text = "Done. Stand up and move.";
        }
    }
};

[STAThread]
int main()
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew FocusTimerForm());
    return 0;
}
