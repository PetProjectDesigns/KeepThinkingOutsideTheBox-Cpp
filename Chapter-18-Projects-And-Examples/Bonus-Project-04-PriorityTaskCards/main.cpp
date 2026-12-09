// Priority Task Cards - Bonus Project 04
//
// The first program in this book where one task is ONE thing.
//
// Projects 01 and 03 kept their data in two arrays that had to stay
// lined up by index. Here a task is a single struct holding its own
// name, priority and state - so there is nothing left to keep in step.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

const int MAX_TASKS = 20;
const int MIN_PRIORITY = 1;
const int MAX_PRIORITY = 5;
const string SPACE = " \t\r\n";

// One task. One name, one priority, one done flag - together.
struct Task {
    string name;
    int priority;
    bool done;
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

// The comparison std::sort uses. Unfinished tasks first, then by
// priority, then alphabetically so the order is never random.
bool byUrgency(const Task& a, const Task& b)
{
    if (a.done != b.done) {
        return !a.done;
    }

    if (a.priority != b.priority) {
        return a.priority < b.priority;
    }

    return a.name < b.name;
}

string stars(int priority)
{
    string out;

    for (int i = 0; i < priority; i++) {
        out += "*";
    }

    return out;
}

// One Task travels as one argument. Compare this with Project 01,
// where every function needed both arrays and the count.
void showTask(const Task& task, int number)
{
    cout << "  " << setw(2) << right << number << ". ["
         << (task.done ? "x" : " ") << "] "
         << setw(6) << left << stars(task.priority)
         << task.name << endl;
}

void showAll(const Task tasks[], int count)
{
    cout << endl;

    if (count == 0) {
        cout << "  No cards yet." << endl;
        return;
    }

    int left = 0;

    for (int i = 0; i < count; i++) {
        showTask(tasks[i], i + 1);

        if (!tasks[i].done) {
            left++;
        }
    }

    cout << endl << "  " << left << " of " << count << " still to do."
         << endl;
}

void addTask(Task tasks[], int& count, const string& name, int priority)
{
    if (count >= MAX_TASKS) {
        cout << "  The deck is full at " << MAX_TASKS << " cards." << endl;
        return;
    }

    // Building the whole task before storing it means a half-made
    // card can never end up in the array.
    Task fresh;
    fresh.name = name;
    fresh.priority = priority;
    fresh.done = false;

    tasks[count] = fresh;
    count++;

    cout << "  Added." << endl;
}

void printMenu()
{
    cout << endl;
    cout << "  A) add a card   D) mark done   S) sort   Q) quit" << endl;
    cout << "  > ";
}

int main()
{
    Task tasks[MAX_TASKS];
    int count = 0;

    cout << endl << "  PRIORITY TASK CARDS" << endl;
    cout << "  One card per job. Priority 1 is most urgent." << endl;

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  Cards down. Pick them up later." << endl << endl;
            return 0;
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            cout << endl << "  Cards down. Pick them up later." << endl << endl;
            return 0;
        }

        if (answer == "A" || answer == "a") {
            cout << "  What is the task? ";

            string name;
            if (!getline(cin, name)) {
                continue;
            }

            name = trim(name);

            if (name.empty()) {
                cout << "  Nothing added." << endl;
                continue;
            }

            cout << "  Priority (" << MIN_PRIORITY << "-" << MAX_PRIORITY
                 << ")? ";

            int priority = 0;
            if (!readNumber(priority) || priority < MIN_PRIORITY
                    || priority > MAX_PRIORITY) {
                cout << "  Priority must be " << MIN_PRIORITY << " to "
                     << MAX_PRIORITY << ". Nothing added." << endl;
                continue;
            }

            addTask(tasks, count, name, priority);
            showAll(tasks, count);
            continue;
        }

        if (answer == "D" || answer == "d") {
            if (count == 0) {
                cout << "  Add a card first." << endl;
                continue;
            }

            cout << "  Which number? ";

            int number = 0;
            if (!readNumber(number) || number < 1 || number > count) {
                cout << "  There is no card " << number << "." << endl;
                continue;
            }

            tasks[number - 1].done = !tasks[number - 1].done;
            showAll(tasks, count);
            continue;
        }

        if (answer == "S" || answer == "s") {
            // One call sorts whole tasks. Nothing has to be kept in
            // step, because there is nothing else to keep in step.
            sort(tasks, tasks + count, byUrgency);
            cout << "  Sorted: unfinished first, most urgent at the top."
                 << endl;
            showAll(tasks, count);
            continue;
        }

        cout << "  Pick A, D, S or Q." << endl;
    }
}
