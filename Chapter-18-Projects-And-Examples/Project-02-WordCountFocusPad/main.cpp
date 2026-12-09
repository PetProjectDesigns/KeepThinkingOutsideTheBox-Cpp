// Word-Count Focus Pad - Project 02
//
// Type or paste anything, end the input, and it tells you what you
// actually wrote: words, characters, sentences and the longest word.
// Progress you can see, from work you already did.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

const int BAR_WIDTH = 30;
const int WORD_GOAL = 50;

// One parcel of results, so the counting function can hand back
// five numbers instead of one. Chapter 8 explains why this beats
// five separate reference parameters.
struct Counts {
    int words;
    int characters;
    int letters;
    int sentences;
    int lines;
    string longestWord;
};

// Strips the punctuation that clings to a word, so "brain," and
// "brain" count as the same length.
string stripEdges(const string& word)
{
    size_t first = 0;
    size_t last = word.length();

    while (first < last && !isalnum(static_cast<unsigned char>(word[first]))) {
        first++;
    }

    while (last > first && !isalnum(static_cast<unsigned char>(word[last - 1]))) {
        last--;
    }

    return word.substr(first, last - first);
}

Counts countText()
{
    Counts result = {0, 0, 0, 0, 0, ""};
    string line;

    // getline returns false at end of input, which is Ctrl+Z then
    // Enter on Windows, or Ctrl+D on Linux and macOS.
    while (getline(cin, line)) {
        result.lines++;
        result.characters += static_cast<int>(line.length());

        for (size_t i = 0; i < line.length(); i++) {
            unsigned char c = static_cast<unsigned char>(line[i]);

            if (isalpha(c)) {
                result.letters++;
            }

            if (c == '.' || c == '!' || c == '?') {
                result.sentences++;
            }
        }

        // istringstream splits a line on whitespace for you, which
        // is far safer than hunting for spaces by hand.
        istringstream words(line);
        string word;

        while (words >> word) {
            result.words++;

            string bare = stripEdges(word);

            if (bare.length() > result.longestWord.length()) {
                result.longestWord = bare;
            }
        }
    }

    return result;
}

void drawBar(int words)
{
    int filled = words * BAR_WIDTH / WORD_GOAL;

    if (filled > BAR_WIDTH) {
        filled = BAR_WIDTH;
    }

    cout << "  [";

    for (int i = 0; i < BAR_WIDTH; i++) {
        cout << (i < filled ? "#" : "-");
    }

    cout << "] " << words << " / " << WORD_GOAL << " words" << endl;
}

void printRow(const string& label, int value)
{
    cout << "  " << setw(16) << left << label << setw(6) << right
         << value << endl;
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
    cout << endl << "  WORD-COUNT FOCUS PAD" << endl << endl;
    cout << "  Type or paste anything. To finish, press Enter to start" << endl;
    cout << "  a fresh line, then Ctrl+Z and Enter (Windows) or Ctrl+D" << endl;
    cout << "  (Linux and macOS)." << endl;
    cout << endl << "  ----------------------------------------" << endl;

    Counts result = countText();

    cout << "  ----------------------------------------" << endl << endl;

    if (result.words == 0) {
        cout << "  Nothing written yet. That is a starting point too."
             << endl << endl;
        waitForEnter();
        return 0;
    }

    printRow("Words", result.words);
    printRow("Characters", result.characters);
    printRow("Letters", result.letters);
    printRow("Sentences", result.sentences);
    printRow("Lines", result.lines);

    cout << endl;
    cout << "  Longest word:  " << result.longestWord << endl;
    cout << endl;

    drawBar(result.words);

    cout << endl;

    if (result.words >= WORD_GOAL) {
        cout << "  You passed the goal. That is a finished thing." << endl;
    } else {
        cout << "  " << (WORD_GOAL - result.words)
             << " more words would hit the goal." << endl;
    }

    cout << endl;
    waitForEnter();

    return 0;
}
