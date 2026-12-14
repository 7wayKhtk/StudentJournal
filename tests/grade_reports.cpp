#include "../Student.h"
#include <sstream>
#include <stdexcept>

namespace {
void checkReport(const std::string& records, bool median, StudentOrder order,
                 StudentGroup group, const std::string& expectedRows) {
    std::istringstream input(records);
    const auto report = makeGradeReport(input, median, order, group);
    const auto expected = studentResultHeader + expectedRows;
    if (report != expected)
        throw std::runtime_error("Expected report:\n" + expected + "Actual report:\n" + report);
}
}

int main() {
    const std::string records = "Zoe Baker 1 5 5\r\n\r\nAmy Clark 3 2 2 10 6\nTom Abel 0 4";
    const std::string boundary = "Zoe Baker 1 5 5 5.00\n";
    const std::string average = "Amy Clark 3 2 2 10 6 5.47\n";
    const std::string median = "Amy Clark 3 2 2 10 6 4.40\n";
    const std::string noHomework = "Tom Abel 0 4 2.40\n";

    checkReport(records, false, StudentOrder::Input, StudentGroup::All, boundary + average + noHomework);
    checkReport(records, false, StudentOrder::Name, StudentGroup::Passed, average + boundary);
    checkReport(records, false, StudentOrder::Input, StudentGroup::Failed, noHomework);
    checkReport(records, true, StudentOrder::Surname, StudentGroup::Failed, noHomework + median);
    checkReport(records, true, StudentOrder::Input, StudentGroup::Passed, boundary);
    checkReport("Zoe Baker 1 5 5", true, StudentOrder::Name, StudentGroup::Failed, "");

    // The unrounded average-based final grade is 4.996, displayed as 5.00.
    std::string almostPassing = "Jane Doe 100 4";
    for (int i = 1; i < 100; ++i) almostPassing += " 5";
    almostPassing += " 5";
    checkReport(almostPassing, false, StudentOrder::Input, StudentGroup::Passed, "");
    checkReport(almostPassing, false, StudentOrder::Input, StudentGroup::Failed,
                almostPassing + " 5.00\n");
}
