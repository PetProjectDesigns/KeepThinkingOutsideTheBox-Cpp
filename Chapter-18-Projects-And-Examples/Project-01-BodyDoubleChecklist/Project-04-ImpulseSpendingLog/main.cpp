// Impulse Spending Log - Project 04
//
// The first program here that remembers anything after it closes.
//
// Two new ideas arrive together, and they belong together: FILES, and
// EXCEPTIONS for when the world does not cooperate. A file you did not
// write, or wrote badly, is the most ordinary source of bad data there
// is - so this is where try and catch earn their keep.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <stdexcept>

using namespace std;

const int MAX_ITEMS = 50;
const string FILENAME = "spending-log.txt";
const string SPACE = " \t\r\n";

struct Purchase {
    string what;
    double amount;
    bool impulse;
};

string trim(const string& text)
{
    size_t first = text.find_first_not_of(SPACE);

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(SPACE);
    return text.substr(first, last - first + 1);
}

// stod throws rather than returning an error code, so the caller has
// to be ready for that. Both failures it can raise are caught here
// and turned into a plain true-or-false answer.
bool parseAmount(const string& text, double& out)
{
    try {
        size_t used = 0;
        double value = stod(text, &used);

        // stod stops at the first character it cannot use. If any
        // non-space text is left, the whole line was not a number.
        string leftover = trim(text.substr(used));

        if (!leftover.empty()) {
            return false;
        }

        if (value <= 0.0) {
            return false;
        }

        out = value;
        return true;
    }
    catch (const invalid_argument&) {
        // Nothing number-like at the start at all.
        return false;
    }
    catch (const out_of_range&) {
        // A number far too large for a double.
        return false;
    }
}

// Writes the whole log. The ofstream closes itself when this function
// ends - that is RAII, and it is why there is no close() call.
bool saveAll(const Purchase items[], int count)
{
    ofstream file(FILENAME);

    if (!file) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        file << (items[i].impulse ? "1" : "0") << "|"
             << items[i].amount << "|"
             << items[i].what << "\n";
    }

    return true;
}

// Reads the log back. A missing file is NOT an error - it just means
// this is the first run.
int loadAll(Purchase items[])
{
    ifstream file(FILENAME);

    if (!file) {
        return 0;
    }

    int count = 0;
    string line;

    while (count < MAX_ITEMS && getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }

        // Split on the two bar characters.
        size_t firstBar = line.find('|');
        size_t secondBar = line.find('|', firstBar + 1);

        if (firstBar == string::npos || secondBar == string::npos) {
            cout << "  Skipping a damaged line in the log." << endl;
            continue;
        }

        string flag = line.substr(0, firstBar);
        string money = line.substr(firstBar + 1, secondBar - firstBar - 1);
        string what = line.substr(secondBar + 1);

        double amount = 0.0;

        if (!parseAmount(money, amount)) {
            cout << "  Skipping a line with an unreadable amount." << endl;
            continue;
        }

        items[count].impulse = (flag == "1");
        items[count].amount = amount;
        items[count].what = what;
        count++;
    }

    return count;
}

void showAll(const Purchase items[], int count)
{
    cout << endl;

    if (count == 0) {
        cout << "  Nothing logged yet." << endl;
        return;
    }

    double total = 0.0;
    double impulseTotal = 0.0;

    cout << "  " << setw(26) << left << "WHAT"
         << setw(10) << right << "AMOUNT"
         << setw(10) << right << "IMPULSE" << endl;

    for (int i = 0; i < count; i++) {
        cout << "  " << setw(26) << left << items[i].what
             << setw(10) << right << fixed << setprecision(2)
             << items[i].amount
             << setw(10) << right << (items[i].impulse ? "yes" : "no")
             << endl;

        total += items[i].amount;

        if (items[i].impulse) {
            impulseTotal += items[i].amount;
        }
    }

    cout << endl;
    cout << "  Total spent:   " << fixed << setprecision(2) << total << endl;
    cout << "  On impulse:    " << fixed << setprecision(2) << impulseTotal;

    if (total > 0.0) {
        cout << "  (" << fixed << setprecision(0)
             << (impulseTotal * 100.0 / total) << "%)";
    }

    cout << endl;
}

void printMenu()
{
    cout << endl;
    cout << "  A) add a purchase   Q) save and quit" << endl;
    cout << "  > ";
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
    Purchase items[MAX_ITEMS];

    cout << endl << "  IMPULSE SPENDING LOG" << endl;

    int count = loadAll(items);

    if (count > 0) {
        cout << "  Loaded " << count << " purchase(s) from "
             << FILENAME << "." << endl;
    } else {
        cout << "  Starting a new log." << endl;
    }

    showAll(items, count);

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            answer = "Q";
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            if (saveAll(items, count)) {
                cout << endl << "  Saved to " << FILENAME << "." << endl;
            } else {
                cout << endl << "  Could not write " << FILENAME
                     << ". Nothing was saved." << endl;
            }

            cout << "  No judgement. Seeing it is the whole job." << endl
                 << endl;
            waitForEnter();
            return 0;
        }

        if (answer == "A" || answer == "a") {
            if (count >= MAX_ITEMS) {
                cout << "  The log is full at " << MAX_ITEMS
                     << " purchases." << endl;
                continue;
            }

            cout << "  What did you buy? ";

            string what;
            if (!getline(cin, what)) {
                continue;
            }

            what = trim(what);

            if (what.empty()) {
                cout << "  Nothing added." << endl;
                continue;
            }

            cout << "  How much? ";

            string money;
            if (!getline(cin, money)) {
                continue;
            }

            double amount = 0.0;

            if (!parseAmount(trim(money), amount)) {
                cout << "  That is not an amount. Nothing added." << endl;
                continue;
            }

            cout << "  Was it an impulse buy? (y/n) ";

            string impulse;
            if (!getline(cin, impulse)) {
                continue;
            }

            impulse = trim(impulse);

            items[count].what = what;
            items[count].amount = amount;
            items[count].impulse = (impulse == "y" || impulse == "Y");
            count++;

            showAll(items, count);
            continue;
        }

        cout << "  Pick A or Q." << endl;
    }
}
