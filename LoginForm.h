#pragma once
#include "DatabaseManager.h"
#include "MainForm.h"
#include "RegisterForm.h"
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace msclr::interop;

namespace SmartBudgetManager {

    public ref class LoginForm : public Form {
    public:
        LoginForm() {
            this->Text = "Login - Smart Budget";
            this->Size = System::Drawing::Size(400, 300);
            // 1. Встановлюємо центр екрана
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::WhiteSmoke;

            db = new DatabaseManager();

            txtLogin = gcnew TextBox();
            txtLogin->Location = System::Drawing::Point(50, 50);
            txtLogin->Width = 280;
            // Прив'язка до лівого, правого та верхнього країв
            txtLogin->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            txtPassword = gcnew TextBox();
            txtPassword->Location = System::Drawing::Point(50, 100);
            txtPassword->Width = 280;
            txtPassword->UseSystemPasswordChar = true;
            txtPassword->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            btnLogin = gcnew Button();
            btnLogin->Text = "Login";
            btnLogin->Location = System::Drawing::Point(50, 160);
            btnLogin->Size = System::Drawing::Size(130, 40);
            btnLogin->BackColor = Color::MediumSeaGreen;
            btnLogin->ForeColor = Color::White;
            btnLogin->FlatStyle = FlatStyle::Flat;
            // Прив'язка до лівого краю та верху
            btnLogin->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left);

            btnRegister = gcnew Button();
            btnRegister->Text = "Register";
            btnRegister->Location = System::Drawing::Point(200, 160);
            btnRegister->Size = System::Drawing::Size(130, 40);
            btnRegister->FlatStyle = FlatStyle::Flat;
            // Прив'язка до правого краю та верху
            btnRegister->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Right);

            btnLogin->Click += gcnew EventHandler(this, &LoginForm::OnLogin);
            btnRegister->Click += gcnew EventHandler(this, &LoginForm::OnRegister);

            Controls->Add(txtLogin);
            Controls->Add(txtPassword);
            Controls->Add(btnLogin);
            Controls->Add(btnRegister);
        }

        ~LoginForm() { delete db; }

    private:
        TextBox^ txtLogin, ^ txtPassword;
        Button^ btnLogin, ^ btnRegister;
        DatabaseManager* db;

        void OnLogin(Object^ sender, EventArgs^ e) {
            std::string login = marshal_as<std::string>(txtLogin->Text);
            std::string pass = marshal_as<std::string>(txtPassword->Text);

            if (db->Login(login, pass)) {
                MainForm^ main = gcnew MainForm();
                main->Show();
                this->Hide();
            }
            else {
                MessageBox::Show("Wrong login or password");
            }
        }

        void OnRegister(Object^ sender, EventArgs^ e) {
            RegisterForm^ reg = gcnew RegisterForm();
            reg->Show();
        }
    };
}
