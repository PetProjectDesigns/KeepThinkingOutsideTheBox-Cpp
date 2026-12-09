// Stuck-Point Spinner - Bonus Project 03
//
// When you cannot decide what to do, this decides for you. Pick the
// kind of stuck you are, and it hands you one small next action.

#include <iostream>
#include <string>
#include <random>

using namespace std;

const int OPTION_COUNT = 6;

// Three fixed sets of suggestions. Arrays of this shape are exactly
// what Chapter 5 covers - a fixed size, known at compile time.
const string STARTING[OPTION_COUNT] = {
    "Set a timer for five minutes and stop when it goes off.",
    "Do the smallest visible piece. Just the first line.",
    "Say the next step out loud before you do it.",
    "Open the file. That is the whole task for now.",
    "Write a bad first version on purpose.",
    "Do the boring part first so the good part is the reward."
};

const string STUCK[OPTION_COUNT] = {
    "Explain the problem out loud to an empty chair.",
    "Write down what you already know. All of it.",
    "Change rooms and take only the one question with you.",
    "Do the opposite of what you tried last.",
    "Break the thing into three pieces and pick the dullest.",
    "Leave a note about where you are and walk away for ten minutes."
};

const string DRAINED[OPTION_COUNT] = {
    "Drink a glass of water before deciding anything.",
    "Stand up and stretch for sixty seconds.",
    "Do a two-minute job you have been ignoring.",
    "Put one thing back where it belongs.",
    "Step outside and look at something far away.",
    "Stop. Genuinely stop. That is a valid answer."
};

// Returns a pointer to the chosen set, or NULL when the choice is
// not one of the three. NULL is how this says "no answer".
const string* chooseSet(const string& answer)
{
    if (answer == "1") {
        return STARTING;
    }
    if (answer == "2") {
        return STUCK;
    }
    if (answer == "3") {
        return DRAINED;
    }
    return NULL;
}

string setName(const string& answer)
{
    if (answer == "1") {
        return "CANNOT START";
    }
    if (answer == "2") {
        return "STUCK PARTWAY";
    }
    return "RUNNING ON EMPTY";
}

void printSet(const string& title, const string options[])
{
    cout << endl << "  " << title << endl;

    for (int i = 0; i < OPTION_COUNT; i++) {
        cout << "    " << (i + 1) << ". " << options[i] << endl;
    }
}

void printMenu()
{
    cout << endl;
    cout << "  What kind of stuck are you?" << endl;
    cout << "    1. I cannot start" << endl;
    cout << "    2. I am stuck partway" << endl;
    cout << "    3. I am running on empty" << endl;
    cout << "    L. List every suggestion" << endl;
    cout << "    Q. Quit" << endl;
    cout << "  > ";
}

int main()
{
    // The modern C++ way to get randomness. random_device seeds the
    // generator so every run is different; mt19937 is the generator
    // itself; uniform_int_distribution keeps the result in range.
    random_device seed;
    mt19937 generator(seed());
    uniform_int_distribution<int> pick(0, OPTION_COUNT - 1);

    cout << endl << "  STUCK-POINT SPINNER" << endl;

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  Come back when you need it." << endl << endl;
            return 0;
        }

        if (answer == "Q" || answer == "q") {
            cout << endl << "  Come back when you need it." << endl << endl;
            return 0;
        }

        if (answer == "L" || answer == "l") {
            printSet("CANNOT START", STARTING);
            printSet("STUCK PARTWAY", STUCK);
            printSet("RUNNING ON EMPTY", DRAINED);
            continue;
        }

        const string* options = chooseSet(answer);

        if (options == NULL) {
            cout << "  Pick 1, 2, 3, L or Q." << endl;
            continue;
        }

        cout << endl << "  " << setName(answer) << endl;
        cout << "  >> " << options[pick(generator)] << endl;
    }
}
