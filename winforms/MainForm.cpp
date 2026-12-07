using namespace System;
using namespace System::IO;
using namespace System::Windows::Forms;

ref class MainForm sealed : public Form {
public:
    MainForm() {
        Text = "Student Grade Calculator v1.0";

        auto menu = gcnew MenuStrip();
        auto fileMenu = gcnew ToolStripMenuItem("&File");
        auto openItem = gcnew ToolStripMenuItem("&Open...");
        openItem->Click += gcnew EventHandler(this, &MainForm::OpenInputFile);
        fileMenu->DropDownItems->Add(openItem);

        auto exitItem = gcnew ToolStripMenuItem("E&xit");
        exitItem->Click += gcnew EventHandler(this, &MainForm::Exit);
        fileMenu->DropDownItems->Add(exitItem);

        auto helpMenu = gcnew ToolStripMenuItem("&Help");
        auto aboutItem = gcnew ToolStripMenuItem("&About");
        aboutItem->Click += gcnew EventHandler(this, &MainForm::ShowAbout);
        helpMenu->DropDownItems->Add(aboutItem);

        menu->Items->Add(fileMenu);
        menu->Items->Add(helpMenu);

        inputTextBox = gcnew TextBox();
        inputTextBox->Multiline = true;
        inputTextBox->ReadOnly = true;
        inputTextBox->WordWrap = false;
        inputTextBox->ScrollBars = ScrollBars::Both;
        inputTextBox->Dock = DockStyle::Fill;
        Controls->Add(inputTextBox);
        Controls->Add(menu);
        MainMenuStrip = menu;
    }

private:
    TextBox^ inputTextBox;

    void OpenInputFile(Object^, EventArgs^) {
        OpenFileDialog dialog;
        dialog.Filter = "Text files (*.txt)|*.txt|All files (*.*)|*.*";
        dialog.RestoreDirectory = true;
        if (dialog.ShowDialog(this) != DialogResult::OK) {
            return;
        }

        try {
            auto input = File::ReadAllText(dialog.FileName);
            inputTextBox->Text = input->Replace("\r\n", "\n")
                                     ->Replace("\r", "\n")
                                     ->Replace("\n", Environment::NewLine);
        } catch (IOException^ error) {
            ShowOpenError(error);
        } catch (UnauthorizedAccessException^ error) {
            ShowOpenError(error);
        }
    }

    void ShowOpenError(Exception^ error) {
        MessageBox::Show(this, error->Message, "Open File", MessageBoxButtons::OK,
                         MessageBoxIcon::Error);
    }

    void Exit(Object^, EventArgs^) {
        Close();
    }

    void ShowAbout(Object^, EventArgs^) {
        MessageBox::Show(this, Text, "About", MessageBoxButtons::OK,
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
