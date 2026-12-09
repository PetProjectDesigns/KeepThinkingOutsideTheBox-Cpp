// Snippet & Idea Vault - Project 05
//
// THE SECOND MILESTONE: the standard library arrives.
//
// Look at what is NOT in this program. No MAX_SNIPPETS. No count
// variable. No loop that shifts every element down one place after a
// delete. No fixed array that runs out. Projects 01 to 04 did all of
// that by hand; vector, map and unique_ptr do it here.

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <map>
#include <memory>
#include <algorithm>
#include <cctype>

using namespace std;

const string SPACE = " \t\r\n";

struct Snippet {
    string title;
    string body;
    string tag;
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

string lower(const string& text)
{
    string out;

    for (size_t i = 0; i < text.length(); i++) {
        out += static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }

    return out;
}

bool contains(const string& haystack, const string& needle)
{
    return lower(haystack).find(lower(needle)) != string::npos;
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

// The vault owns its snippets through unique_ptr, so nothing is ever
// deleted by hand and nothing can leak.
void showOne(const unique_ptr<Snippet>& snippet, int number)
{
    cout << "  " << setw(3) << right << number << ". "
         << setw(28) << left << snippet->title
         << "[" << snippet->tag << "]" << endl;

    if (!snippet->body.empty()) {
        cout << "       " << snippet->body << endl;
    }
}

void showAll(const vector<unique_ptr<Snippet>>& vault)
{
    cout << endl;

    if (vault.empty()) {
        cout << "  The vault is empty." << endl;
        return;
    }

    // A range-based for, and the reference avoids copying anything.
    int number = 1;

    for (const unique_ptr<Snippet>& snippet : vault) {
        showOne(snippet, number);
        number++;
    }

    cout << endl << "  " << vault.size() << " snippet(s) held." << endl;
}

void showTags(const vector<unique_ptr<Snippet>>& vault)
{
    // A map counts things without you ever asking whether a key is
    // already there. Touching a missing key creates it set to zero.
    map<string, int> counts;

    for (const unique_ptr<Snippet>& snippet : vault) {
        counts[snippet->tag]++;
    }

    cout << endl;

    if (counts.empty()) {
        cout << "  No tags yet." << endl;
        return;
    }

    cout << "  TAGS (a map keeps them sorted for you)" << endl;

    for (const pair<const string, int>& entry : counts) {
        cout << "    " << setw(20) << left << entry.first
             << setw(4) << right << entry.second << endl;
    }
}

void search(const vector<unique_ptr<Snippet>>& vault, const string& needle)
{
    // A lambda: a small function written where it is used. It captures
    // needle by reference so it can see it.
    auto isMatch = [&needle](const unique_ptr<Snippet>& snippet) {
        return contains(snippet->title, needle)
            || contains(snippet->body, needle)
            || contains(snippet->tag, needle);
    };

    long long hits = count_if(vault.begin(), vault.end(), isMatch);

    cout << endl << "  " << hits << " match(es) for \"" << needle << "\""
         << endl;

    int number = 1;

    for (const unique_ptr<Snippet>& snippet : vault) {
        if (isMatch(snippet)) {
            showOne(snippet, number);
        }

        number++;
    }
}

void printMenu()
{
    cout << endl;
    cout << "  A) add   F) find   T) tags   S) sort   D) delete   Q) quit"
         << endl;
    cout << "  > ";
}

int main()
{
    vector<unique_ptr<Snippet>> vault;

    cout << endl << "  SNIPPET & IDEA VAULT" << endl;
    cout << "  Somewhere to put a thought so you can stop holding it."
         << endl;

    for (;;) {
        printMenu();

        string answer;
        if (!getline(cin, answer)) {
            cout << endl << "  Vault closed. Nothing was lost." << endl << endl;
            return 0;
        }

        answer = trim(answer);

        if (answer == "Q" || answer == "q") {
            cout << endl << "  Vault closed. Nothing was lost." << endl << endl;
            return 0;
        }

        if (answer == "A" || answer == "a") {
            cout << "  Title? ";

            string title;
            if (!getline(cin, title)) {
                continue;
            }

            title = trim(title);

            if (title.empty()) {
                cout << "  Nothing added." << endl;
                continue;
            }

            cout << "  Note (Enter to skip)? ";

            string body;
            if (!getline(cin, body)) {
                continue;
            }

            cout << "  Tag? ";

            string tag;
            if (!getline(cin, tag)) {
                continue;
            }

            tag = trim(tag);

            if (tag.empty()) {
                tag = "untagged";
            }

            // make_unique builds the snippet and hands over ownership.
            // push_back grows the vector - there is no size to check.
            unique_ptr<Snippet> fresh = make_unique<Snippet>();
            fresh->title = title;
            fresh->body = trim(body);
            fresh->tag = lower(tag);

            vault.push_back(move(fresh));

            cout << "  Added." << endl;
            showAll(vault);
            continue;
        }

        if (answer == "F" || answer == "f") {
            if (vault.empty()) {
                cout << "  Nothing to search yet." << endl;
                continue;
            }

            cout << "  Find what? ";

            string needle;
            if (!getline(cin, needle)) {
                continue;
            }

            needle = trim(needle);

            if (needle.empty()) {
                cout << "  Nothing to look for." << endl;
                continue;
            }

            search(vault, needle);
            continue;
        }

        if (answer == "T" || answer == "t") {
            showTags(vault);
            continue;
        }

        if (answer == "S" || answer == "s") {
            // Sorting owning pointers works because sort MOVES them
            // rather than copying. A unique_ptr cannot be copied.
            sort(vault.begin(), vault.end(),
                 [](const unique_ptr<Snippet>& a,
                    const unique_ptr<Snippet>& b) {
                     return lower(a->title) < lower(b->title);
                 });

            cout << "  Sorted by title." << endl;
            showAll(vault);
            continue;
        }

        if (answer == "D" || answer == "d") {
            if (vault.empty()) {
                cout << "  Nothing to delete." << endl;
                continue;
            }

            cout << "  Delete which number? ";

            int number = 0;
            if (!readNumber(number) || number < 1
                    || number > static_cast<int>(vault.size())) {
                cout << "  There is no snippet " << number << "." << endl;
                continue;
            }

            // ONE line. Compare Project 03, which shifted every later
            // element down by hand. erase closes the gap, and the
            // unique_ptr frees the snippet on its way out.
            vault.erase(vault.begin() + (number - 1));

            cout << "  Deleted." << endl;
            showAll(vault);
            continue;
        }

        cout << "  Pick A, F, T, S, D or Q." << endl;
    }
}
