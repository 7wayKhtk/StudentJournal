#ifndef STUDENT_SORT_H
#define STUDENT_SORT_H

#include "Student.h"
#include <algorithm>
#include <list>

// If two students have the same first name, compare their surnames.
inline bool compareNames(const Student& a, const Student& b) {
    if (a.getName() == b.getName()) return a.getSurname() < b.getSurname();
    return a.getName() < b.getName();
}

inline bool compareSurnames(const Student& a, const Student& b) {
    if (a.getSurname() == b.getSurname()) return a.getName() < b.getName();
    return a.getSurname() < b.getSurname();
}

// The form uses a vector. The SD1 console also uses this function for deque.
template <typename Container>
void sortStudents(Container& students, StudentOrder order) {
    if (order == StudentOrder::Name) {
        std::sort(students.begin(), students.end(), compareNames);
    } else if (order == StudentOrder::Surname) {
        std::sort(students.begin(), students.end(), compareSurnames);
    }
}

// Lists have their own sorting function.
inline void sortStudents(std::list<Student>& students, StudentOrder order) {
    if (order == StudentOrder::Name) {
        students.sort(compareNames);
    } else if (order == StudentOrder::Surname) {
        students.sort(compareSurnames);
    }
}

#endif
