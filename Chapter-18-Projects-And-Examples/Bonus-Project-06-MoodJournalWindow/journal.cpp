// journal.cpp - the engine's workings. Ordinary C++ throughout.

#include "journal.h"

#include <fstream>
#include <sstream>
#include <algorithm>

bool Journal::add(const std::string& day, int energy, int mood,
                  const std::string& note)
{
    if (energy < 1 || energy > 10 || mood < 1 || mood > 10) {
        return false;
    }

    MoodEntry fresh;
    fresh.day = day;
    fresh.energy = energy;
    fresh.mood = mood;
    fresh.note = note;

    entries.push_back(fresh);
    return true;
}

int Journal::size() const
{
    return static_cast<int>(entries.size());
}

const MoodEntry& Journal::at(int index) const
{
    return entries[index];
}

double Journal::averageEnergy() const
{
    if (entries.empty()) {
        return 0.0;
    }

    double total = 0.0;

    for (const MoodEntry& entry : entries) {
        total += entry.energy;
    }

    return total / entries.size();
}

double Journal::averageMood() const
{
    if (entries.empty()) {
        return 0.0;
    }

    double total = 0.0;

    for (const MoodEntry& entry : entries) {
        total += entry.mood;
    }

    return total / entries.size();
}

int Journal::peak() const
{
    int best = 1;

    for (const MoodEntry& entry : entries) {
        best = std::max(best, std::max(entry.energy, entry.mood));
    }

    return best;
}

bool Journal::save(const std::string& path) const
{
    std::ofstream file(path);

    if (!file) {
        return false;
    }

    for (const MoodEntry& entry : entries) {
        file << entry.energy << "|" << entry.mood << "|"
             << entry.day << "|" << entry.note << "\n";
    }

    return true;
}

bool Journal::load(const std::string& path)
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
        std::string energyText;
        std::string moodText;
        std::string day;
        std::string note;

        if (!std::getline(in, energyText, '|')) continue;
        if (!std::getline(in, moodText, '|')) continue;
        if (!std::getline(in, day, '|')) continue;
        std::getline(in, note);

        try {
            add(day, std::stoi(energyText), std::stoi(moodText), note);
        }
        catch (const std::exception&) {
            // A damaged line is skipped, never fatal.
            continue;
        }
    }

    return true;
}

void Journal::clear()
{
    entries.clear();
}
