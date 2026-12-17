#pragma once

#include "../Student.h"
#include <sstream>
#include <stdexcept>

using namespace System;
using namespace System::Text;
using namespace System::Runtime::InteropServices;

// Windows Forms uses String^ and the SD1 calculator reads std::string.
// Copy UTF-8 bytes between them so names with accents keep their spelling.
inline std::string ToUtf8(String^ text) {
    auto bytes = Encoding::UTF8->GetBytes(text);
    std::string result(bytes->Length, '\0');
    if (bytes->Length > 0) {
        Marshal::Copy(bytes, 0, IntPtr(result.data()), bytes->Length);
    }
    return result;
}

inline String^ CalculateReport(String^ input, bool useMedian, StudentOrder order, StudentGroup group) {
    std::istringstream records(ToUtf8(input));
    std::string report = makeGradeReport(records, useMedian, order, group);

    if (report.size() > Int32::MaxValue) {
        throw std::length_error("The grade report is too large to display.");
    }

    auto bytes = gcnew array<Byte>(static_cast<int>(report.size()));
    Marshal::Copy(IntPtr(report.data()), bytes, 0, bytes->Length);
    String^ text = Encoding::UTF8->GetString(bytes);
    return text->Replace("\n", Environment::NewLine);
}
