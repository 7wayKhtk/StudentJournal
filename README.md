# Student Grade Calculator v1.0

Youssef El Qouqi · VVK

This Windows Forms application uses the C++ grade calculator from SD1. Open a file of student records, calculate final grades, and save all students or just the students who passed or failed.

## Install on Windows

1. Download **StudentJournalSetup.exe** from the [GitHub release](https://github.com/7wayKhtk/StudentJournal/releases/latest). For a direct Windows Installer installation, choose **StudentJournal.msi**. Either file installs the same application.
2. Run the downloaded installer on 64-bit Windows with .NET Framework 4.8 or later. Approve the installation when Windows asks.
3. Open **Student Grade Calculator** from the Start menu.

The program and the sample file are in `C:\Program Files\VVK\Youssef_ElQouqi\`. To uninstall, select **Student Grade Calculator** in Windows **Settings → Apps**.

## Try it with the sample

1. Choose **File → Open…** and select `students.txt` from the installation folder. The text box shows the input records.
2. Choose **Calculate → Homework Average** or **Homework Median**. The last number on each result line is the final grade.
3. Use **Sort** to select input order, first name, or surname. Use **Results** to select all students, passed students, or failed students. A group with no students contains only the header.
4. Choose **File → Save Results…** and select a new file in Documents. To save a reusable copy of the original records, choose **File → Save Input As…**.

**Help → About** shows the author and grade formula. **File → Exit** closes the program.

## Understanding one record

```text
Amy Clark 3 2 2 10 6
```

Amy has three homework grades (2, 2, 10) and an exam grade of 6. The program uses 40% homework and 60% exam.

| Method | Homework value | Final grade | Group |
| --- | ---: | ---: | --- |
| Average | 14 ÷ 3 | 5.47 | Passed |
| Median | 2 | 4.40 | Failed |

Each line contains a first name, a surname, the homework count, that many homework grades, and the exam grade. Use one word for each name, a homework count from 0 to 1000, and whole-number grades from 1 to 10. Zero homework grades give a homework value of zero. The program skips blank lines and reports the line number of an invalid record.

A student passes when the **unrounded** grade is at least 5. The report rounds grades to two decimal places. The program reads plain text, so no encryption key is needed.

## Build from source

In Visual Studio Installer, select **Desktop development with C++**, **C++/CLI support for v143 build tools**, and the **.NET Framework 4.8 targeting pack**. Open `StudentJournal.sln` in Visual Studio 2022, choose **Release** and **x64**, then press **Ctrl+F5**.

To rebuild the installers, install WiX Toolset 3.14.1 and open a fresh Visual Studio 2022 Developer Command Prompt in the repository folder. Run the following command.

```bat
installer\build.cmd
```

The script compiles the program and places both installers in `build-installer\`.

## Reading the code

- Start in [MainForm.cpp](winforms/MainForm.cpp). Follow `OpenInputFile`, `ChooseMethod`, `ShowReport`, and `SaveResults` in that order.
- [Student.cpp](Student.cpp) reads the records, calculates the average or median, and formats the report. [StudentSort.h](StudentSort.h) compares student names.
- [ReportText.h](winforms/ReportText.h) converts text between Windows Forms and C++ using UTF-8. [TextFiles.h](winforms/TextFiles.h) finishes writing a temporary file before replacing a previous result.
- [StudentJournal.wxs](installer/StudentJournal.wxs) defines the installer identity, files, Start menu shortcut, and installation folder. [Setup.wxs](installer/Setup.wxs) puts the MSI inside the setup wizard.

The original SD1 console project has its own entry point in `main.cpp`. Its [earlier documentation](docs/sd1/README.md) describes the console benchmarks. On Linux, run `make test` with a C++17 compiler and Python 3 to check the shared grade logic and the console program.
