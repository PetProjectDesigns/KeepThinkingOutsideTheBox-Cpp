// dashboard.cpp - the engine's workings.

#include "dashboard.h"

#include <fstream>
#include <sstream>
#include <algorithm>

namespace adhd {

Entry::Entry(const std::string& day)
    : day_(day)
{
}

Entry::~Entry()
{
}

const std::string& Entry::day() const
{
    return day_;
}

TaskEntry::TaskEntry(const std::string& day, const std::string& name,
                     int priority)
    : Entry(day), name_(name), priority_(priority)
{
}

std::string TaskEntry::kind() const
{
    return "task";
}

std::string TaskEntry::describe() const
{
    std::ostringstream out;
    out << "[";

    for (int i = 0; i < priority_; i++) {
        out << "*";
    }

    for (int i = priority_; i < 5; i++) {
        out << " ";
    }

    out << "] " << name_;
    return out.str();
}

MoodEntry::MoodEntry(const std::string& day, int energy, int mood)
    : Entry(day), energy_(energy), mood_(mood)
{
}

std::string MoodEntry::kind() const
{
    return "mood";
}

std::string MoodEntry::describe() const
{
    std::ostringstream out;
    out << "energy " << energy_ << "/10, mood " << mood_ << "/10";
    return out.str();
}

int MoodEntry::energy() const
{
    return energy_;
}

int MoodEntry::mood() const
{
    return mood_;
}

WinEntry::WinEntry(const std::string& day, const std::string& what)
    : Entry(day), what_(what)
{
}

std::string WinEntry::kind() const
{
    return "win";
}

std::string WinEntry::describe() const
{
    return "WIN: " + what_;
}

void Dashboard::addTask(const std::string& day, const std::string& name,
                        int priority)
{
    entries.push_back(std::make_unique<TaskEntry>(day, name, priority));
}

void Dashboard::addMood(const std::string& day, int energy, int mood)
{
    entries.push_back(std::make_unique<MoodEntry>(day, energy, mood));
}

void Dashboard::addWin(const std::string& day, const std::string& what)
{
    entries.push_back(std::make_unique<WinEntry>(day, what));
}

int Dashboard::size() const
{
    return static_cast<int>(entries.size());
}

const Entry& Dashboard::at(int index) const
{
    return *entries[index];
}

int Dashboard::countOf(const std::string& kind) const
{
    // A lambda. Legal here, error C3923 inside a form.
    return static_cast<int>(std::count_if(entries.begin(), entries.end(),
        [&kind](const std::unique_ptr<Entry>& entry) {
            return entry->kind() == kind;
        }));
}

std::vector<std::string> Dashboard::describeKind(const std::string& kind) const
{
    std::vector<std::string> out;

    for (const std::unique_ptr<Entry>& entry : entries) {
        if (entry->kind() == kind) {
            // The SAME call gives a different answer per type. That
            // is polymorphism doing the work.
            out.push_back(entry->day() + "  " + entry->describe());
        }
    }

    return out;
}

double Dashboard::averageEnergy() const
{
    double total = 0.0;
    int seen = 0;

    for (const std::unique_ptr<Entry>& entry : entries) {
        // dynamic_cast asks "is this one actually a MoodEntry?" and
        // returns null when it is not.
        const MoodEntry* mood = dynamic_cast<const MoodEntry*>(entry.get());

        if (mood != nullptr) {
            total += mood->energy();
            seen++;
        }
    }

    return seen == 0 ? 0.0 : total / seen;
}

bool Dashboard::save(const std::string& path) const
{
    std::ofstream file(path);

    if (!file) {
        return false;
    }

    for (const std::unique_ptr<Entry>& entry : entries) {
        file << entry->kind() << "|" << entry->day() << "|"
             << entry->describe() << "\n";
    }

    return true;
}

bool Dashboard::load(const std::string& path)
{
    std::ifstream file(path);

    if (!file) {
        return false;
    }

    entries.clear();

    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::istringstream in(line);
        std::string kind;
        std::string day;
        std::string text;

        if (!std::getline(in, kind, '|')) continue;
        if (!std::getline(in, day, '|')) continue;
        std::getline(in, text);

        // Saved entries reload as wins, which keeps the file format
        // simple and readable. Room For Expansion covers doing better.
        if (kind == "mood") {
            addMood(day, 5, 5);
        } else if (kind == "task") {
            addTask(day, text, 3);
        } else {
            addWin(day, text);
        }
    }

    return true;
}

void Dashboard::clear()
{
    entries.clear();
}

}
