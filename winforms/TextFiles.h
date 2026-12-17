#pragma once

using namespace System;
using namespace System::IO;

// Finish writing in the same folder before replacing a previous report.
// If the write fails, the previous file is still available.
inline void WriteTextFile(String^ destination, String^ content) {
    bool overwrite = File::Exists(destination);
    String^ folder = Path::GetDirectoryName(destination);
    String^ temporary = Path::Combine(folder, Path::GetRandomFileName());

    auto stream = File::Open(temporary, FileMode::CreateNew, FileAccess::Write);
    try {
        {
            StreamWriter writer(stream);
            writer.Write(content);
        } // Closing the writer also closes the file before it is moved.

        if (overwrite) {
            File::Replace(temporary, destination, nullptr);
        } else {
            File::Move(temporary, destination);
        }
    } catch (Exception^) {
        delete stream;
        File::Delete(temporary);
        throw;
    }
}
