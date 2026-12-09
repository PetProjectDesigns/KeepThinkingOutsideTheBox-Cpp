// Focus Session Timer - Bonus Project 02
//
// A countdown you can see. Pick a focus length and a break length,
// confirm, then watch the clock run down on one line.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <thread>

using namespace std;

const int BAR_WIDTH = 30;
const int MIN_MINUTES = 1;
const int MAX_MINUTES = 120;

// What reading a line of input turned out to be. Three different
// things can go "wrong", and they deserve three different answers.
const int INPUT_NUMBER = 1;   // a usable number
const int INPUT_BLANK = 0;    // the user just pressed Enter
const int INPUT_EOF = -1;     // the input has run out entirely
const int INPUT_JUNK = -2;    // something was typed, but not a number

// Turns 1505 seconds into "25:05".
string formatTime(int totalSeconds)
{
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;

    ostringstream out;
    out << setfill('0') << setw(2) << minutes << ":"
        << setfill('0') << setw(2) << seconds;
    return out.str();
}

// Reads one line and decides what it was. The reference parameter is
// how this function hands a number back as well as a verdict.
int readNumber(int& out)
{
    string line;

    if (!getline(cin, line)) {
        return INPUT_EOF;
    }

    istringstream in(line);
    int value = 0;

    if (!(in >> value)) {
        // Nothing number-like at all. Was the line simply empty?
        string rest;
        if (!(istringstream(line) >> rest)) {
            return INPUT_BLANK;
        }
        return INPUT_JUNK;
    }

    // A number came out, but was the WHOLE line a number? If anything
    // else is still waiting, "25 minutes" would silently become 25.
    string leftover;
    if (in >> leftover) {
        return INPUT_JUNK;
    }

    out = value;
    return INPUT_NUMBER;
}

// Keeps asking until the answer is a number inside the range.
// Enter on its own accepts the suggested value; typing nonsense
// asks again rather than silently choosing for you.
int askMinutes(const string& label, int fallback)
{
    int value = 0;

    for (;;) {
        cout << "  " << label << " (" << MIN_MINUTES << "-" << MAX_MINUTES
             << ", Enter for " << fallback << "): ";

        switch (readNumber(value)) {
        case INPUT_NUMBER:
            if (value >= MIN_MINUTES && value <= MAX_MINUTES) {
                return value;
            }
            cout << "  That is outside " << MIN_MINUTES << " to "
                 << MAX_MINUTES << ". Try again." << endl;
            break;

        case INPUT_BLANK:
            return fallback;

        case INPUT_EOF:
            cout << endl << "  Using " << fallback << "." << endl;
            return fallback;

        default:
            cout << "  That is not a number. Try again." << endl;
            break;
        }
    }
}

// Draws the progress bar in place, using \r to return to the
// start of the same line instead of moving down.
// NOTE: the parameter is "remaining", not "left". A variable named
// "left" would hide std::left, the alignment manipulator used below.
void drawProgress(const string& label, int remaining, int total)
{
    int done = total - remaining;
    int filled = total > 0 ? done * BAR_WIDTH / total : 0;

    cout << "\r  " << setw(6) << left << label << " "
         << formatTime(remaining) << "  [";

    for (int i = 0; i < BAR_WIDTH; i++) {
        cout << (i < filled ? "#" : "-");
    }

    cout << "]";
    cout.flush();
}

void runCountdown(const string& label, int minutes)
{
    int total = minutes * 60;

    for (int remaining = total; remaining > 0; remaining--) {
        drawProgress(label, remaining, total);
        // Standard C++ since C++11, and it works on every system.
        this_thread::sleep_for(chrono::seconds(1));
    }

    drawProgress(label, 0, total);
    cout << endl;
}

// Waits for Enter, so a window opened by double-clicking does not
// vanish the instant the result is shown. cin.clear() first: if the
// input already ended, the stream is in a failed state and getline
// would return at once without waiting.
void waitForEnter()
{
    cout << "  Press Enter to close. " << flush;
    cin.clear();

    string ignored;
    getline(cin, ignored);
}

int main()
{
    cout << endl << "  FOCUS SESSION TIMER" << endl << endl;

    int focus = askMinutes("Focus minutes", 25);
    int rest = askMinutes("Break minutes", 5);

    cout << endl;
    cout << "  Focus " << formatTime(focus * 60) << ", then a break of "
         << formatTime(rest * 60) << "." << endl;
    cout << "  Press Enter to start, or Ctrl+C to stop at any time." << endl;
    cout << "  > ";

    // Waiting for Enter. End of input means "not now", which is
    // also how this program can be checked automatically.
    string go;
    if (!getline(cin, go)) {
        cout << endl << "  Not started." << endl << endl;
        return 0;
    }

    cout << endl;
    runCountdown("FOCUS", focus);
    cout << endl << "  Focus done. Stand up." << endl << endl;

    runCountdown("BREAK", rest);
    cout << endl << "  Break over. Go again." << endl << endl;
    waitForEnter();

    return 0;
}
