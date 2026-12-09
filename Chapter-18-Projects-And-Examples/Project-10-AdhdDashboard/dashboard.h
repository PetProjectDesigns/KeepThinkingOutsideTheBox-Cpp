// dashboard.h - the ENGINE for Project 10, the capstone.
//
// Everything this program knows lives in the adhd namespace. Nothing
// in here knows a window exists, and every technique used is one a
// ref class would have rejected: a vector as a direct member, unique_ptr
// ownership, and lambdas in the .cpp file.

#ifndef DASHBOARD_H
#define DASHBOARD_H

#include <string>
#include <vector>
#include <memory>

namespace adhd {

// The base class. Every kind of entry is one of these.
class Entry {
public:
    Entry(const std::string& day);

    // VIRTUAL, and so is the destructor. Chapter 9 warns about
    // forgetting the second one; here is why it matters.
    virtual ~Entry();

    virtual std::string kind() const = 0;
    virtual std::string describe() const = 0;

    const std::string& day() const;

private:
    std::string day_;
};

class TaskEntry : public Entry {
public:
    TaskEntry(const std::string& day, const std::string& name, int priority);

    std::string kind() const override;
    std::string describe() const override;

private:
    std::string name_;
    int priority_;
};

class MoodEntry : public Entry {
public:
    MoodEntry(const std::string& day, int energy, int mood);

    std::string kind() const override;
    std::string describe() const override;

    int energy() const;
    int mood() const;

private:
    int energy_;
    int mood_;
};

class WinEntry : public Entry {
public:
    WinEntry(const std::string& day, const std::string& what);

    std::string kind() const override;
    std::string describe() const override;

private:
    std::string what_;
};

class Dashboard {
public:
    void addTask(const std::string& day, const std::string& name, int priority);
    void addMood(const std::string& day, int energy, int mood);
    void addWin(const std::string& day, const std::string& what);

    int size() const;
    const Entry& at(int index) const;

    // How many entries of one kind - counted with a lambda.
    int countOf(const std::string& kind) const;

    // Every entry of one kind, already described.
    std::vector<std::string> describeKind(const std::string& kind) const;

    double averageEnergy() const;

    bool save(const std::string& path) const;
    bool load(const std::string& path);
    void clear();

private:
    // A vector of OWNING pointers to a base class - the shape that
    // makes polymorphism work. Impossible as a ref class member.
    std::vector<std::unique_ptr<Entry>> entries;
};

}

#endif
