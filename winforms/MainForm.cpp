#include "../Student.h"
#include <sstream>
#include <stdexcept>

using namespace System;
using namespace System::IO;
using namespace System::Runtime::InteropServices;
using namespace System::Text;
using namespace System::Windows::Forms;

ref class MainForm sealed : public Form {
public:
    MainForm() {
        Text = ProgramName;
        ClientSize = System::Drawing::Size(640, 400);

        auto menu = gcnew MenuStrip();
        auto fileMenu = gcnew ToolStripMenuItem("&File");
        auto openItem = gcnew ToolStripMenuItem("&Open...");
        openItem->Click += gcnew EventHandler(this, &MainForm::OpenInputFile);
        fileMenu->DropDownItems->Add(openItem);

        saveInputItem = gcnew ToolStripMenuItem("Save &Input As...");
        saveInputItem->Enabled = false;
        saveInputItem->Click += gcnew EventHandler(this, &MainForm::SaveInput);
        fileMenu->DropDownItems->Add(saveInputItem);

        saveResultsItem = gcnew ToolStripMenuItem("Save &Results...");
        saveResultsItem->Enabled = false;
        saveResultsItem->Click += gcnew EventHandler(this, &MainForm::SaveResults);
        fileMenu->DropDownItems->Add(saveResultsItem);

        auto exitItem = gcnew ToolStripMenuItem("E&xit");
        exitItem->Click += gcnew EventHandler(this, &MainForm::Exit);
        fileMenu->DropDownItems->Add(exitItem);

        calculateMenu = gcnew ToolStripMenuItem("&Calculate");
        calculateMenu->Enabled = false;
        auto averageItem = gcnew ToolStripMenuItem("Homework &Average");
        averageItem->Click += gcnew EventHandler(this, &MainForm::CalculateAverage);
        calculateMenu->DropDownItems->Add(averageItem);
        auto medianItem = gcnew ToolStripMenuItem("Homework &Median");
        medianItem->Click += gcnew EventHandler(this, &MainForm::CalculateMedian);
        calculateMenu->DropDownItems->Add(medianItem);

        auto sortMenu = gcnew ToolStripMenuItem("&Sort");
        selectedSortItem = AddOption(sortMenu, "&Input Order", static_cast<int>(StudentOrder::Input));
        selectedSortItem->Checked = true;
        AddOption(sortMenu, "&Name", static_cast<int>(StudentOrder::Name));
        AddOption(sortMenu, "&Surname", static_cast<int>(StudentOrder::Surname));

        resultsMenu = gcnew ToolStripMenuItem("&Results");
        resultsMenu->Enabled = false;
        allStudentsItem = AddOption(resultsMenu, "All Students", static_cast<int>(StudentGroup::All));
        AddOption(resultsMenu, "Passed", static_cast<int>(StudentGroup::Passed));
        AddOption(resultsMenu, "Failed", static_cast<int>(StudentGroup::Failed));
        selectedGroupItem = allStudentsItem;
        selectedGroupItem->Checked = true;

        auto helpMenu = gcnew ToolStripMenuItem("&Help");
        auto aboutItem = gcnew ToolStripMenuItem("&About");
        aboutItem->Click += gcnew EventHandler(this, &MainForm::ShowAbout);
        helpMenu->DropDownItems->Add(aboutItem);

        menu->Items->Add(fileMenu);
        menu->Items->Add(calculateMenu);
        menu->Items->Add(sortMenu);
        menu->Items->Add(resultsMenu);
        menu->Items->Add(helpMenu);

        displayTextBox = gcnew TextBox();
        displayTextBox->Multiline = true;
        displayTextBox->ReadOnly = true;
        displayTextBox->WordWrap = false;
        displayTextBox->ScrollBars = ScrollBars::Both;
        displayTextBox->Dock = DockStyle::Fill;
        Controls->Add(displayTextBox);
        Controls->Add(menu);
        MainMenuStrip = menu;
    }

private:
    literal String^ ProgramName = "Student Grade Calculator v1.0";
    literal String^ TextFileFilter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
    TextBox^ displayTextBox;
    ToolStripMenuItem^ calculateMenu;
    ToolStripMenuItem^ saveInputItem;
    ToolStripMenuItem^ saveResultsItem;
    ToolStripMenuItem^ selectedSortItem;
    ToolStripMenuItem^ resultsMenu;
    ToolStripMenuItem^ allStudentsItem;
    ToolStripMenuItem^ selectedGroupItem;
    String^ inputPath;
    String^ inputText;
    String^ resultText;
    bool lastUseMedian;

    ToolStripMenuItem^ AddOption(ToolStripMenuItem^ menu, String^ label, int value) {
        auto item = gcnew ToolStripMenuItem(label);
        item->Tag = value;
        item->Click += gcnew EventHandler(this, &MainForm::SelectReportOption);
        menu->DropDownItems->Add(item);
        return item;
    }

    void SelectReportOption(Object^ sender, EventArgs^) {
        auto option = safe_cast<ToolStripMenuItem^>(sender);
        if (option == selectedSortItem || option == selectedGroupItem) return;

        if (option->OwnerItem == resultsMenu) {
            if (!Calculate(lastUseMedian, selectedSortItem, option)) return;
            selectedGroupItem->Checked = false;
            selectedGroupItem = option;
        } else {
            if (resultText != nullptr && !Calculate(lastUseMedian, option, selectedGroupItem)) return;
            selectedSortItem->Checked = false;
            selectedSortItem = option;
        }
        option->Checked = true;
    }

    void OpenInputFile(Object^, EventArgs^) {
        OpenFileDialog dialog;
        dialog.Filter = TextFileFilter;
        dialog.RestoreDirectory = true;
        if (dialog.ShowDialog(this) != System::Windows::Forms::DialogResult::OK) {
            return;
        }

        try {
            auto openedText = File::ReadAllText(dialog.FileName)->Replace("\r\n", "\n")
                                                               ->Replace("\r", "\n");
            displayTextBox->Text = openedText->Replace("\n", Environment::NewLine);
            inputPath = dialog.FileName;
            inputText = openedText;
            resultText = nullptr;
            Text = ProgramName;
            selectedGroupItem->Checked = false;
            selectedGroupItem = allStudentsItem;
            selectedGroupItem->Checked = true;
            resultsMenu->Enabled = false;
            calculateMenu->Enabled = true;
            saveInputItem->Enabled = true;
            saveResultsItem->Enabled = false;
        } catch (IOException^ error) {
            ShowError("Open File", error->Message);
        } catch (UnauthorizedAccessException^ error) {
            ShowError("Open File", error->Message);
        }
    }

    void CalculateAverage(Object^, EventArgs^) {
        Calculate(false, selectedSortItem, selectedGroupItem);
    }

    void CalculateMedian(Object^, EventArgs^) {
        Calculate(true, selectedSortItem, selectedGroupItem);
    }

    bool Calculate(bool useMedian, ToolStripMenuItem^ sortOption, ToolStripMenuItem^ groupOption) {
        try {
            auto encodedInput = Encoding::UTF8->GetBytes(inputText);
            std::string nativeInput(encodedInput->Length, '\0');
            if (encodedInput->Length > 0) {
                Marshal::Copy(encodedInput, 0, IntPtr(nativeInput.data()), encodedInput->Length);
            }
            std::istringstream records(nativeInput);
            const auto order = static_cast<StudentOrder>(safe_cast<int>(sortOption->Tag));
            const auto group = static_cast<StudentGroup>(safe_cast<int>(groupOption->Tag));
            auto report = makeGradeReport(records, useMedian, order, group);
            if (report.size() > static_cast<std::size_t>(Int32::MaxValue)) {
                throw std::length_error("The grade report is too large to display.");
            }
            auto encodedReport = gcnew array<Byte>(static_cast<int>(report.size()));
            Marshal::Copy(IntPtr(report.data()), encodedReport, 0, encodedReport->Length);
            auto formattedReport = Encoding::UTF8->GetString(encodedReport)
                                                   ->Replace("\n", Environment::NewLine);
            displayTextBox->Text = formattedReport;
            resultText = formattedReport;
            Text = String::Concat(ProgramName, " - ", groupOption->Text);
            lastUseMedian = useMedian;
            resultsMenu->Enabled = true;
            saveResultsItem->Enabled = true;
            return true;
        } catch (const std::exception& error) {
            ShowError("Calculate Grades", gcnew String(error.what()));
            return false;
        }
    }

    void SaveInput(Object^, EventArgs^) {
        SaveTextFile("Save Input As", inputText->Replace("\n", Environment::NewLine));
    }

    void SaveResults(Object^, EventArgs^) {
        SaveTextFile("Save Results", resultText);
    }

    void SaveTextFile(String^ title, String^ content) {
        SaveFileDialog dialog;
        dialog.Title = title;
        dialog.Filter = TextFileFilter;
        dialog.DefaultExt = "txt";
        dialog.RestoreDirectory = true;
        if (dialog.ShowDialog(this) != System::Windows::Forms::DialogResult::OK) {
            return;
        }

        try {
            auto destination = Path::GetFullPath(dialog.FileName);
            if (String::Equals(destination, Path::GetFullPath(inputPath),
                               StringComparison::OrdinalIgnoreCase)) {
                ShowError(title, "Choose a separate destination to keep the open input file intact.");
                return;
            }
            WriteTextFile(destination, content);
        } catch (IOException^ error) {
            ShowError(title, error->Message);
        } catch (UnauthorizedAccessException^ error) {
            ShowError(title, error->Message);
        }
    }

    void WriteTextFile(String^ destination, String^ content) {
        bool overwrite = File::Exists(destination);
        auto temporary = Path::Combine(Path::GetDirectoryName(destination), Path::GetRandomFileName());
        auto stream = File::Open(temporary, FileMode::CreateNew, FileAccess::Write, FileShare::None);
        try {
            {
                StreamWriter writer(stream);
                writer.Write(content);
            }
            if (overwrite) {
                File::Replace(temporary, destination, nullptr);
            } else {
                File::Move(temporary, destination);
            }
        } finally {
            delete stream;
            File::Delete(temporary);
        }
    }

    void ShowError(String^ title, String^ message) {
        MessageBox::Show(this, message, title, MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    void Exit(Object^, EventArgs^) {
        Close();
    }

    void ShowAbout(Object^, EventArgs^) {
        MessageBox::Show(this, ProgramName, "About", MessageBoxButtons::OK,
                         MessageBoxIcon::Information);
    }
};

[STAThreadAttribute]
int main(array<String^>^) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew MainForm());
    return 0;
}
