#ifndef STUDENT_SORT_H
#define STUDENT_SORT_H

#include "Student.h"
#include <algorithm>
#include <list>
#include <type_traits>

template <typename Container>
void sortStudents(Container& students, StudentOrder order) {
    if (order == StudentOrder::Input) return;

    auto compare = [order](const Student& a, const Student& b) {
        if (order == StudentOrder::Name) {
            if (a.getName() != b.getName()) return a.getName() < b.getName();
            return a.getSurname() < b.getSurname();
        }
        if (a.getSurname() != b.getSurname()) return a.getSurname() < b.getSurname();
        return a.getName() < b.getName();
    };
    if constexpr (std::is_same_v<Container, std::list<Student>>) students.sort(compare);
    else std::sort(students.begin(), students.end(), compare);
}

#endif
