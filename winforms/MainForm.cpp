using namespace System;
using namespace System::Windows::Forms;

ref class MainForm sealed : public Form {
public:
    MainForm() {
        Text = "Student Grade Calculator v1.0";

        auto menu = gcnew MenuStrip();
        auto fileMenu = gcnew ToolStripMenuItem("&File");
        auto exitItem = gcnew ToolStripMenuItem("E&xit");
        exitItem->Click += gcnew EventHandler(this, &MainForm::Exit);
        fileMenu->DropDownItems->Add(exitItem);

        auto helpMenu = gcnew ToolStripMenuItem("&Help");
        auto aboutItem = gcnew ToolStripMenuItem("&About");
        aboutItem->Click += gcnew EventHandler(this, &MainForm::ShowAbout);
        helpMenu->DropDownItems->Add(aboutItem);

        menu->Items->Add(fileMenu);
        menu->Items->Add(helpMenu);
        Controls->Add(menu);
        MainMenuStrip = menu;
    }

private:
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
