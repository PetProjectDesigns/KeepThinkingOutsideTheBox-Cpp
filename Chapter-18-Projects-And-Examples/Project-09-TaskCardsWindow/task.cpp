// task.cpp - the engine's workings.
//
// Everything the program actually DOES lives here, in plain C++ with
// no CLR anywhere. Compare the lambda in sortByUrgency with the note
// in the chapter: that line would not compile inside a form.

#include "task.h"

#include <algorithm>

void TaskList::add(const std::string& name, int priority)
{
    Task fresh;
    fresh.name = name;
    fresh.priority = priority;
    fresh.done = false;

    tasks.push_back(fresh);
}

bool TaskList::toggle(int index)
{
    if (index < 0 || index >= static_cast<int>(tasks.size())) {
        return false;
    }

    tasks[index].done = !tasks[index].done;
    return true;
}

bool TaskList::remove(int index)
{
    if (index < 0 || index >= static_cast<int>(tasks.size())) {
        return false;
    }

    tasks.erase(tasks.begin() + index);
    return true;
}

void TaskList::sortByUrgency()
{
    // A LAMBDA. Legal here, error C3923 inside a ref class.
    std::sort(tasks.begin(), tasks.end(),
              [](const Task& a, const Task& b) {
                  if (a.done != b.done) {
                      return !a.done;
                  }

                  if (a.priority != b.priority) {
                      return a.priority < b.priority;
                  }

                  return a.name < b.name;
              });
}

int TaskList::size() const
{
    return static_cast<int>(tasks.size());
}

int TaskList::remaining() const
{
    int left = 0;

    for (const Task& task : tasks) {
        if (!task.done) {
            left++;
        }
    }

    return left;
}

const Task& TaskList::at(int index) const
{
    return tasks[index];
}
