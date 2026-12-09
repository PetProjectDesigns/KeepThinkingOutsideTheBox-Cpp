// Today's One Thing - Bonus Project 01
//
// Asks for the single most important thing today, then prints it
// back as a card you can leave on the screen.

// Microsoft's compiler warns about localtime, which is standard C++.
// This line turns that off. Every other compiler ignores it.
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

const int CARD_WIDTH = 60;
const string SPACE = " \t\r\n";

// Returns the text with spaces, tabs and newlines removed from both ends.
string trim(const string& text)
{
    size_t first = text.find_first_not_of(SPACE);

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(SPACE);
    return text.substr(first, last - first + 1);
}

// Prints one line of the card, padded out to the full width.
void printPadded(const string& text)
{
    int gap = CARD_WIDTH - 4 - static_cast<int>(text.length());

    if (gap < 0) {
        gap = 0;
    }

    cout << "| " << text << setw(gap) << "" << " |" << endl;
}

void printRule()
{
    cout << "+";

    for (int i = 0; i < CARD_WIDTH - 2; i++) {
        cout << "-";
    }

    cout << "+" << endl;
}

// Returns today's date, for example "Wednesday, 04 March 2026".
string todaysDate()
{
    time_t now = time(NULL);
    tm* local = localtime(&now);

    if (local == NULL) {
        return "";
    }

    char buffer[64];
    strftime(buffer, sizeof buffer, "%A, %d %B %Y", local);
    return string(buffer);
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
    cout << endl;
    cout << "  " << todaysDate() << endl;
    cout << endl;
    cout << "  What is the ONE thing that would make today a win?" << endl;
    cout << "  > ";

    string thing;

    // getline reads the WHOLE line, spaces and all. See Step 3.
    if (!getline(cin, thing)) {
        cout << endl;
        cout << "  Nothing entered. That is allowed too." << endl << endl;
        return 0;
    }

    thing = trim(thing);

    if (thing.empty()) {
        cout << endl;
        cout << "  Nothing entered. That is allowed too." << endl << endl;
        waitForEnter();
        return 0;
    }

    cout << endl;
    printRule();
    printPadded("");
    printPadded("  TODAY, THIS IS THE WIN");
    printPadded("");
    printPadded(thing);
    printPadded("");
    printRule();
    cout << endl;
    cout << "  Everything else is optional." << endl << endl;
    waitForEnter();

    return 0;
}
