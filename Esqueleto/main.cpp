#include "MainController.h"
#include "Form1.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace VisionArtificial;

[STAThread]
int main(array<String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    MainController^ controlador = gcnew MainController();
    Form1^ form = gcnew Form1(controlador);

    Application::Run(form);

    return 0;
}