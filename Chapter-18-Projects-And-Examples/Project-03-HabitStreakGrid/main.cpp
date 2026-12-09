// Habit Streak Grid - Project 03
//
// A week of habits as a grid you can see. Tick a day, watch the row
// fill up, and let the longest run speak for itself.
//
// NOTE: the habit names live in one array and the ticks live in a
// SECOND, two-dimensional one. Keeping them lined up by row is your
// job, not the language's. A struct fixes that (Chapter 8).

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>

using namespace std;

const int MAX_HABITS = 5;
const int DAYS = 7;
const string SPACE = " \t\r\n";
const string DAY_NAMES[DAYS] = {
    "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"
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

// Reads a whole line and turns it into a number. Returns false when
// the line was not a number, so the caller can ask again.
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

// The longest run of consecutive ticked days in one row.
int longestRun(const bool row[])
{
    int best = 0;
    int run = 0;

    for (int day = 0; day < DAYS; day++) {
        if (row[day]) {
            run++;

            if (run > best) {
                best = run;
            }
        } else {
            run = 0;
        }
    }

    return best;
}

int countTicks(const bool row[])
{
    int total = 0;

    for (int day = 0; day < DAYS; day++) {
        if (row[day]) {
            total++;
        }
    }

    return total;
}

// A two-dimensional array parameter must state every dimension
// except the first, which is why this says [][DAYS].
void showGrid(const string names[], const bool grid[][DAYS], int count)
{
    cout << endl;

    if (count == 0) {
        cout << "  No habits yet. Add one with A." << endl;
        return;
    }

    cout << "  " << setw(14) << left << "HABIT";

    for (int day = 0; day < DAYS; day++) {
        cout << setw(4) << left << DAY_NAMES[day];
    }

    cout << setw(6) << right << "RUN" << setw(6) << right << "DONE" << endl;

    for (int habit = 0; habit < count; habit++) {
        cout << "  " << setw(14) << left << names[habit];

        for (int day = 0; day < DAYS; day++) {
            cout << setw(4) << left << (grid[habit][day] ? "[x]" : "[ ]");
        }

        cout << setw(6) << right << longestRun(grid[habit])
             << setw(6) << right << countTicks(grid[habit]) << endl;
    }
}

void addHabit(string names[], bool grid[][DAYS], int& count, const string& name)
{
    if (count >= MAX_HABITS) {
        cout << "  Five habits is plenty. Finish one first." << endl;
        return;
    }

    names[count] = name;

    // A new row starts empty. Nothing sets this for you.
    for (int day = 0; day < DAYS; day++) {
        grid[count][day] = false;
    }

    count++;
    cout << "  Added." << endl;
}

void printMenu()
{
    cout << endl;
    cout << "  A) add a habit   T) tick a day   Q) quit" << endl;
    cout << "  > ";
}

int main()
{
    string names[MAX_HABITS];
    bool grid[MAX_HABITS][DAYS];
    int count = 0;

    cout << endl << "  HABIT STREAK GRID" << endl;
    cout << "  Seven days, up to five habits. Tick what you did." << endl;

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  The grid keeps until next time." << endl << endl;
            return 0;
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            cout << endl << "  The grid keeps until next time." << endl << endl;
            return 0;
        }

        if (answer == "A" || answer == "a") {
            cout << "  Name of the habit? ";

            string name;
            if (!getline(cin, name)) {
                continue;
            }

            name = trim(name);

            if (name.empty()) {
                cout << "  Nothing added." << endl;
                continue;
            }

            addHabit(names, grid, count, name);
            showGrid(names, grid, count);
            continue;
        }

        if (answer == "T" || answer == "t") {
            if (count == 0) {
                cout << "  Add a habit first." << endl;
                continue;
            }

            cout << "  Which habit (1-" << count << ")? ";

            int habit = 0;
            if (!readNumber(habit) || habit < 1 || habit > count) {
                cout << "  There is no habit " << habit << "." << endl;
                continue;
            }

            cout << "  Which day (1-" << DAYS << ", Mon is 1)? ";

            int day = 0;
            if (!readNumber(day) || day < 1 || day > DAYS) {
                cout << "  There is no day " << day << "." << endl;
                continue;
            }

            // Two subtractions, because both numbers came from a human.
            grid[habit - 1][day - 1] = !grid[habit - 1][day - 1];
            showGrid(names, grid, count);
            continue;
        }

        cout << "  Pick A, T or Q." << endl;
    }
}
