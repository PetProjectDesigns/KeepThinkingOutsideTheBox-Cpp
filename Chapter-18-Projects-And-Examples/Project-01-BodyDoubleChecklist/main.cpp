// Body-Double Checklist - Project 01
//
// A checklist that sits with you while you work. Add the steps,
// tick them off one at a time, and watch the bar fill up.
//
// NOTE: this program stores each task across TWO arrays that have to
// stay lined up by index. That is deliberate, and it is the pain
// a struct removes (Chapter 8 covers it).

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

const int MAX_TASKS = 20;
const int BAR_WIDTH = 24;
const string SPACE = " \t\r\n";

string trim(const string& text)
{
    size_t first = text.find_first_not_of(SPACE);

    if (first == string::npos) {
        return "";
    }

    size_t last = text.find_last_not_of(SPACE);
    return text.substr(first, last - first + 1);
}

// Both arrays and the count travel together, because one task is
// really "names[i] plus done[i]" and nothing in the language says so.
void addTask(string names[], bool done[], int& count, const string& name)
{
    if (count >= MAX_TASKS) {
        cout << "  The list is full at " << MAX_TASKS << " steps." << endl;
        return;
    }

    names[count] = name;
    done[count] = false;
    count++;

    cout << "  Added." << endl;
}

// count is passed by reference so this function can change the
// caller's variable. That is what the & means - Chapter 4.
void toggleTask(bool done[], int count, int number)
{
    if (number < 1 || number > count) {
        cout << "  There is no step " << number << "." << endl;
        return;
    }

    done[number - 1] = !done[number - 1];
}

int countDone(const bool done[], int count)
{
    int total = 0;

    for (int i = 0; i < count; i++) {
        if (done[i]) {
            total++;
        }
    }

    return total;
}

void drawBar(int finished, int count)
{
    int filled = count > 0 ? finished * BAR_WIDTH / count : 0;
    int percent = count > 0 ? finished * 100 / count : 0;

    cout << "  [";

    for (int i = 0; i < BAR_WIDTH; i++) {
        cout << (i < filled ? "#" : "-");
    }

    cout << "] " << percent << "%" << endl;
}

void showList(const string names[], const bool done[], int count)
{
    cout << endl;

    if (count == 0) {
        cout << "  Nothing on the list yet." << endl;
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "  " << setw(2) << (i + 1) << ". ["
             << (done[i] ? "x" : " ") << "] " << names[i] << endl;
    }

    cout << endl;
    drawBar(countDone(done, count), count);
}

int main()
{
    string names[MAX_TASKS];
    bool done[MAX_TASKS];
    int count = 0;

    cout << endl << "  BODY-DOUBLE CHECKLIST" << endl;
    cout << "  I will sit here with you. Add a step, then tick it off."
         << endl;

    for (;;) {
        cout << endl;
        cout << "  A) add a step   T) tick one off   Q) quit" << endl;
        cout << "  > ";

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  Session over. What you did still counts."
                 << endl << endl;
            return 0;
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            cout << endl << "  Session over. What you did still counts."
                 << endl << endl;
            return 0;
        }

        if (answer == "A" || answer == "a") {
            cout << "  What is the step? ";

            string name;
            if (!getline(cin, name)) {
                continue;
            }

            name = trim(name);

            if (name.empty()) {
                cout << "  Nothing added." << endl;
                continue;
            }

            addTask(names, done, count, name);
            showList(names, done, count);
            continue;
        }

        if (answer == "T" || answer == "t") {
            if (count == 0) {
                cout << "  Add a step first." << endl;
                continue;
            }

            cout << "  Which number? ";

            string line;
            if (!getline(cin, line)) {
                continue;
            }

            int number = 0;
            // A whole line that is not a number leaves number at 0,
            // which toggleTask rejects for us.
            if (!(istringstream(line) >> number)) {
                number = 0;
            }

            toggleTask(done, count, number);
            showList(names, done, count);
            continue;
        }

        cout << "  Pick A, T or Q." << endl;
    }
}
