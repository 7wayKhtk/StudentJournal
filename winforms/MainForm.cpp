#include "ReportText.h"
#include "TextFiles.h"

using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;

[assembly: System::Reflection::AssemblyTitle("Student Grade Calculator")];
[assembly: System::Reflection::AssemblyCompany("VVK")];
[assembly: System::Reflection::AssemblyVersion("1.0.0.0")];

ref class MainForm sealed : public Form {
private:
    literal String^ ProgramName = "Student Grade Calculator v1.0";
    literal String^ TextFiles = "Text files (*.txt)|*.txt|All files (*.*)|*.*";

    TextBox^ display;
    String^ inputPath;
    String^ inputText;
    String^ resultText;
    bool useMedian;
    StudentOrder sortOrder;
    StudentGroup currentGroup;

    ToolStripMenuItem^ saveInput;
    ToolStripMenuItem^ saveResults;
    ToolStripMenuItem^ calculateMenu;
    ToolStripMenuItem^ average;
    ToolStripMenuItem^ median;
    ToolStripMenuItem^ inputOrder;
    ToolStripMenuItem^ byName;
    ToolStripMenuItem^ bySurname;
    ToolStripMenuItem^ resultsMenu;
    ToolStripMenuItem^ allStudents;
    ToolStripMenuItem^ passed;
    ToolStripMenuItem^ failed;

public:
    MainForm() {
        Text = ProgramName;
        ClientSize = System::Drawing::Size(720, 420);

        display = gcnew TextBox();
        display->Font = gcnew System::Drawing::Font("Consolas", 11);
        display->Multiline = true;
        display->ReadOnly = true;
        display->WordWrap = false;
        display->ScrollBars = ScrollBars::Both;
        display->Dock = DockStyle::Fill;
        Controls->Add(display);

        CreateMenus();
        calculateMenu->Enabled = false;
        saveInput->Enabled = false;
        sortOrder = StudentOrder::Input;
        inputOrder->Checked = true;
        ResetResults();
    }

private:
    // Each menu item calls its own click handler or shares one with related choices.
    ToolStripMenuItem^ AddItem(ToolStripMenuItem^ menu, String^ label, EventHandler^ onClick) {
        auto item = gcnew ToolStripMenuItem(label);
        item->Click += onClick;
        menu->DropDownItems->Add(item);
        return item;
    }

    void CreateMenus() {
        auto file = gcnew ToolStripMenuItem("&File");
        AddItem(file, "&Open...", gcnew EventHandler(this, &MainForm::OpenInputFile));
        saveInput = AddItem(file, "Save &Input As...", gcnew EventHandler(this, &MainForm::SaveInput));
        saveResults = AddItem(file, "Save &Results...", gcnew EventHandler(this, &MainForm::SaveResults));
        AddItem(file, "E&xit", gcnew EventHandler(this, &MainForm::Exit));

        calculateMenu = gcnew ToolStripMenuItem("&Calculate");
        auto calculate = gcnew EventHandler(this, &MainForm::ChooseMethod);
        average = AddItem(calculateMenu, "Homework &Average", calculate);
        median = AddItem(calculateMenu, "Homework &Median", calculate);

        auto sort = gcnew ToolStripMenuItem("&Sort");
        auto reorder = gcnew EventHandler(this, &MainForm::ChooseOrder);
        inputOrder = AddItem(sort, "&Input Order", reorder);
        byName = AddItem(sort, "&Name", reorder);
        bySurname = AddItem(sort, "&Surname", reorder);

        resultsMenu = gcnew ToolStripMenuItem("&Results");
        auto filter = gcnew EventHandler(this, &MainForm::ChooseGroup);
        allStudents = AddItem(resultsMenu, "All Students", filter);
        passed = AddItem(resultsMenu, "Passed", filter);
        failed = AddItem(resultsMenu, "Failed", filter);

        auto help = gcnew ToolStripMenuItem("&Help");
        AddItem(help, "&About", gcnew EventHandler(this, &MainForm::ShowAbout));

        MainMenuStrip = gcnew MenuStrip();
        MainMenuStrip->Items->Add(file);
        MainMenuStrip->Items->Add(calculateMenu);
        MainMenuStrip->Items->Add(sort);
        MainMenuStrip->Items->Add(resultsMenu);
        MainMenuStrip->Items->Add(help);
        Controls->Add(MainMenuStrip);
    }

    void ResetResults() {
        Text = ProgramName;
        resultText = nullptr;
        currentGroup = StudentGroup::All;
        average->Checked = false;
        median->Checked = false;
        allStudents->Checked = true;
        passed->Checked = false;
        failed->Checked = false;
        resultsMenu->Enabled = false;
        saveResults->Enabled = false;
    }

    void OpenInputFile(Object^, EventArgs^) {
        OpenFileDialog dialog;
        dialog.Filter = TextFiles;
        dialog.RestoreDirectory = true;
        if (dialog.ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

        try {
            // Keep the original records so sorting or filtering never changes the input.
            String^ records = File::ReadAllText(dialog.FileName);
            records = records->Replace("\r\n", "\n")->Replace("\r", "\n");
            display->Text = records->Replace("\n", Environment::NewLine);
            inputText = records;
            inputPath = dialog.FileName;
            ResetResults();
            calculateMenu->Enabled = true;
            saveInput->Enabled = true;
        } catch (Exception^ error) {
            ShowError("Open File", error->Message);
        }
    }

    void ChooseMethod(Object^ sender, EventArgs^) {
        ShowReport(sender == median, sortOrder, currentGroup);
    }

    void ChooseOrder(Object^ sender, EventArgs^) {
        StudentOrder order = StudentOrder::Input;
        if (sender == byName) order = StudentOrder::Name;
        if (sender == bySurname) order = StudentOrder::Surname;

        // A sort order can be chosen before the first calculation.
        if (resultText != nullptr && !ShowReport(useMedian, order, currentGroup)) return;
        sortOrder = order;
        inputOrder->Checked = (sender == inputOrder);
        byName->Checked = (sender == byName);
        bySurname->Checked = (sender == bySurname);
    }

    void ChooseGroup(Object^ sender, EventArgs^) {
        StudentGroup group = StudentGroup::All;
        if (sender == passed) group = StudentGroup::Passed;
        if (sender == failed) group = StudentGroup::Failed;
        ShowReport(useMedian, sortOrder, group);
    }

    bool ShowReport(bool useHomeworkMedian, StudentOrder order, StudentGroup group) {
        try {
            String^ report = CalculateReport(inputText, useHomeworkMedian, order, group);
            display->Text = report;
            resultText = report;
            useMedian = useHomeworkMedian;
            currentGroup = group;

            average->Checked = !useMedian;
            median->Checked = useMedian;
            allStudents->Checked = (group == StudentGroup::All);
            passed->Checked = (group == StudentGroup::Passed);
            failed->Checked = (group == StudentGroup::Failed);

            String^ groupName = allStudents->Text;
            if (passed->Checked) groupName = passed->Text;
            if (failed->Checked) groupName = failed->Text;
            Text = ProgramName + " - " + groupName;
            resultsMenu->Enabled = true;
            saveResults->Enabled = true;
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
        dialog.Filter = TextFiles;
        dialog.DefaultExt = "txt";
        dialog.RestoreDirectory = true;
        if (dialog.ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;

        try {
            String^ destination = Path::GetFullPath(dialog.FileName);
            if (String::Equals(destination, Path::GetFullPath(inputPath),
                               StringComparison::OrdinalIgnoreCase)) {
                ShowError(title, "Choose a different file to keep the original records.");
                return;
            }
            WriteTextFile(destination, content);
        } catch (Exception^ error) {
            ShowError(title, error->Message);
        }
    }

    void ShowError(String^ title, String^ message) {
        MessageBox::Show(this, message, title, MessageBoxButtons::OK, MessageBoxIcon::Error);
    }

    void ShowAbout(Object^, EventArgs^) {
        String^ details = ProgramName + "\r\nYoussef El Qouqi, VVK\r\n\r\n"
            "Final grade = 40% homework average or median + 60% exam.";
        MessageBox::Show(this, details, "About", MessageBoxButtons::OK, MessageBoxIcon::Information);
    }

    void Exit(Object^, EventArgs^) {
        Close();
    }
};

[STAThreadAttribute]
int main(array<String^>^) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    Application::Run(gcnew MainForm());
    return 0;
}
