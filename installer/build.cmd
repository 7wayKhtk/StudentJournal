@echo off
setlocal
rem Run from a Visual Studio 2022 Developer Command Prompt with WiX 3.14 installed.
cd /d "%~dp0.."
set "WixBin=%WIX%bin"
set "CrtDir=%VCToolsRedistDir%x64\Microsoft.VC143.CRT"

if not exist "%WixBin%\candle.exe" (
    echo WiX Toolset 3.14 is required. Check the WIX environment variable.
    exit /b 1
)
if not exist "%CrtDir%\msvcp140.dll" (
    echo Open a Visual Studio 2022 Developer Command Prompt with C++ installed.
    exit /b 1
)

rem 1. Compile the Windows Forms program.
msbuild winforms\StudentGradeCalculator.WinForms.vcxproj /t:Build /p:Configuration=Release /p:Platform=x64 /verbosity:minimal
if errorlevel 1 exit /b 1

rem 2. Package the program, sample file and C++ runtime as a 64-bit MSI.
if not exist build-installer mkdir build-installer
"%WixBin%\candle.exe" -arch x64 "-dCrtDir=%CrtDir%" -out build-installer\StudentJournal.wixobj installer\StudentJournal.wxs
if errorlevel 1 exit /b 1
"%WixBin%\light.exe" -out build-installer\StudentJournal.msi build-installer\StudentJournal.wixobj
if errorlevel 1 exit /b 1

rem 3. Wrap that MSI in a setup wizard.
"%WixBin%\candle.exe" -ext WixBalExtension -out build-installer\Setup.wixobj installer\Setup.wxs
if errorlevel 1 exit /b 1
"%WixBin%\light.exe" -ext WixBalExtension -out build-installer\StudentJournalSetup.exe build-installer\Setup.wixobj
if errorlevel 1 exit /b 1

echo Created build-installer\StudentJournal.msi and build-installer\StudentJournalSetup.exe
