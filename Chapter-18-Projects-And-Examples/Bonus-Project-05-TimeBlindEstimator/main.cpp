// Time-Blind Estimator - Bonus Project 05
//
// THE MILESTONE: the first class in this book.
//
// A struct (Bonus Project 04) is data you can reach into from anywhere. A
// class keeps its data private and decides for itself what is allowed
// to happen to it - which is exactly what this program needs, because
// a record with a negative duration would quietly poison every
// average that came after it.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

const int MAX_RECORDS = 30;
const int MAX_MINUTES = 6000;
const string SPACE = " \t\r\n";

// Still a plain struct, because a single record has no rules of its
// own. Structs and classes work together; one does not replace the other.
struct Estimate {
    string name;
    int guessed;
    int actual;
};

class EstimateLog {
private:
    // Nothing outside this class can touch either of these. That is
    // the whole point - see Step 2 in the chapter.
    Estimate records[MAX_RECORDS];
    int count;

public:
    // The constructor runs when an EstimateLog is created, and its
    // job is to make sure the object starts out valid.
    EstimateLog()
    {
        count = 0;
    }

    bool isFull() const
    {
        return count >= MAX_RECORDS;
    }

    int size() const
    {
        return count;
    }

    // The only way in. Every rule about what a record may contain
    // lives here, so it cannot be bypassed.
    bool add(const string& name, int guessed, int actual)
    {
        if (isFull()) {
            return false;
        }

        if (name.empty()) {
            return false;
        }

        if (guessed < 1 || guessed > MAX_MINUTES) {
            return false;
        }

        if (actual < 1 || actual > MAX_MINUTES) {
            return false;
        }

        records[count].name = name;
        records[count].guessed = guessed;
        records[count].actual = actual;
        count++;

        return true;
    }

    // const on the end means "this method promises not to change
    // the object". The compiler enforces it.
    const Estimate& at(int index) const
    {
        return records[index];
    }

    // Your personal time factor: how much longer things really take.
    // Returns 0.0 when there is nothing to average, which the caller
    // checks rather than dividing by zero.
    double factor() const
    {
        if (count == 0) {
            return 0.0;
        }

        double totalGuessed = 0.0;
        double totalActual = 0.0;

        for (int i = 0; i < count; i++) {
            totalGuessed += records[i].guessed;
            totalActual += records[i].actual;
        }

        return totalActual / totalGuessed;
    }

    int predict(int guessed) const
    {
        double f = factor();

        if (f == 0.0) {
            return guessed;
        }

        return static_cast<int>(guessed * f + 0.5);
    }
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

bool readNumber(int& out)
{
    string line;

    if (!getline(cin, line)) {
        return false;
    }

    istringstream in(line);
    int value = 0;

    if (!(in >> value)) {
        return false;
    }

    string leftover;
    if (in >> leftover) {
        return false;
    }

    out = value;
    return true;
}

// Takes the log by const reference: it can read the object but the
// compiler will not let it change anything.
void showLog(const EstimateLog& log)
{
    cout << endl;

    if (log.size() == 0) {
        cout << "  Nothing logged yet." << endl;
        return;
    }

    cout << "  " << setw(22) << left << "TASK"
         << setw(9) << right << "GUESSED"
         << setw(9) << right << "ACTUAL"
         << setw(9) << right << "FACTOR" << endl;

    for (int i = 0; i < log.size(); i++) {
        const Estimate& record = log.at(i);
        double each = static_cast<double>(record.actual) / record.guessed;

        cout << "  " << setw(22) << left << record.name
             << setw(9) << right << record.guessed
             << setw(9) << right << record.actual
             << setw(9) << right << fixed << setprecision(2) << each
             << endl;
    }

    cout << endl;
    cout << "  Your time factor is " << fixed << setprecision(2)
         << log.factor() << "x" << endl;

    if (log.factor() > 1.0) {
        cout << "  Things take longer than you think. That is the norm."
             << endl;
    } else {
        cout << "  You are estimating well. Trust yourself a little more."
             << endl;
    }
}

void printMenu()
{
    cout << endl;
    cout << "  A) add a finished task   P) predict   Q) quit" << endl;
    cout << "  > ";
}

int main()
{
    EstimateLog log;

    cout << endl << "  TIME-BLIND ESTIMATOR" << endl;
    cout << "  Log what you guessed against what it really took." << endl;

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  Logged off. The pattern keeps." << endl << endl;
            return 0;
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            cout << endl << "  Logged off. The pattern keeps." << endl << endl;
            return 0;
        }

        if (answer == "A" || answer == "a") {
            if (log.isFull()) {
                cout << "  The log is full at " << MAX_RECORDS
                     << " records." << endl;
                continue;
            }

            cout << "  What was the task? ";

            string name;
            if (!getline(cin, name)) {
                continue;
            }

            name = trim(name);

            cout << "  Minutes you GUESSED it would take? ";

            int guessed = 0;
            if (!readNumber(guessed)) {
                cout << "  That is not a number. Nothing added." << endl;
                continue;
            }

            cout << "  Minutes it ACTUALLY took? ";

            int actual = 0;
            if (!readNumber(actual)) {
                cout << "  That is not a number. Nothing added." << endl;
                continue;
            }

            // One call, one answer. The class decided, not this code.
            if (!log.add(name, guessed, actual)) {
                cout << "  That record was not valid. Nothing added." << endl;
                continue;
            }

            cout << "  Added." << endl;
            showLog(log);
            continue;
        }

        if (answer == "P" || answer == "p") {
            if (log.size() == 0) {
                cout << "  Log a task or two first." << endl;
                continue;
            }

            cout << "  How many minutes do you think the next one is? ";

            int guessed = 0;
            if (!readNumber(guessed) || guessed < 1) {
                cout << "  That is not a number of minutes." << endl;
                continue;
            }

            cout << endl << "  You said " << guessed << " minutes." << endl;
            cout << "  Based on your own history, allow "
                 << log.predict(guessed) << "." << endl;
            continue;
        }

        cout << "  Pick A, P or Q." << endl;
    }
}
