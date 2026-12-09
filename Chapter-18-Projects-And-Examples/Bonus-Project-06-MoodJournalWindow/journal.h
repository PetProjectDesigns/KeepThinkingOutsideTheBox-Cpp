// journal.h - the ENGINE for Bonus Project 06.
//
// Records, averages and the save file. No window anywhere in here.

#ifndef JOURNAL_H
#define JOURNAL_H

#include <string>
#include <vector>

struct MoodEntry {
    std::string day;
    int energy;
    int mood;
    std::string note;
};

class Journal {
public:
    // Returns false when the values are outside 1-10.
    bool add(const std::string& day, int energy, int mood,
             const std::string& note);

    int size() const;
    const MoodEntry& at(int index) const;

    double averageEnergy() const;
    double averageMood() const;

    // Highest value either line reaches, used to scale the chart.
    int peak() const;

    bool save(const std::string& path) const;
    bool load(const std::string& path);
    void clear();

private:
    std::vector<MoodEntry> entries;
};

#endif
