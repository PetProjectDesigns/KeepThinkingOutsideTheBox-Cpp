// task.h - the ENGINE for Project 09.
//
// Nothing in this file knows a window exists. It is ordinary standard
// C++, exactly like the console projects, and it could be dropped into
// one without a single change.

#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>

// A plain struct, with no window anywhere in it.
struct Task {
    std::string name;
    int priority;
    bool done;
};

// An ordinary C++ class - NOT a ref class. That distinction is the
// whole point of this file: because this is native, it can hold a
// std::vector as a direct member and use lambdas inside its methods.
// A form can do neither.
class TaskList {
public:
    void add(const std::string& name, int priority);
    bool toggle(int index);
    bool remove(int index);
    void sortByUrgency();

    int size() const;
    int remaining() const;
    const Task& at(int index) const;

private:
    std::vector<Task> tasks;
};

#endif
