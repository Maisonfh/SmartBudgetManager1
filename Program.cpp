#include "LoginForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(cli::array<System::String^>^ args)
{
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    SmartBudgetManager::LoginForm^ form = gcnew SmartBudgetManager::LoginForm();
    Application::Run(form);

    return 0;
}