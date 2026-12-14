#ifndef STUDENT_H
#define STUDENT_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class Student {
private:
    std::string name;
    std::string surname;
    std::vector<int> homework;
    int exam;
    double finalGrade;

public:
    Student();
    Student(const std::string& name, const std::string& surname);
    Student(const Student& other);
    Student& operator=(const Student& other);
    ~Student();

    friend std::istream& operator>>(std::istream& in, Student& student);
    friend std::ostream& operator<<(std::ostream& out, const Student& student);

    double calculateFinalGrade(bool useMedian) const;
    void generateRandomGrades(int homeworkCount);
    void addHomeworkGrade(int grade);
    void setExam(int grade);

    std::string getName() const;
    std::string getSurname() const;
    double getFinalGrade() const;
    double getHomeworkAverage() const;
    double getHomeworkMedian() const;
    int getExam() const;
};

enum class StudentOrder { Input, Name, Surname };
enum class StudentGroup { All, Passed, Failed };

inline StudentGroup gradeGroup(double grade) {
    return grade >= 5.0 ? StudentGroup::Passed : StudentGroup::Failed;
}

extern const char studentResultHeader[];

bool parseStudentRecord(const std::string& line, std::size_t lineNumber, Student& student);
void writeStudentResult(std::ostream& output, const Student& student, bool useMedian,
                        StudentGroup group = StudentGroup::All);
std::string makeGradeReport(std::istream& input, bool useMedian,
                            StudentOrder order = StudentOrder::Input,
                            StudentGroup group = StudentGroup::All);

#endif
