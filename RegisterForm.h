#pragma once
#include "DatabaseManager.h"
#include <msclr/marshal_cppstd.h>

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace msclr::interop;

namespace SmartBudgetManager {

    public ref class RegisterForm : public Form {
    public:
        RegisterForm() {
            this->Text = "Create Account";
            this->Size = System::Drawing::Size(350, 400);
            // 1. Встановлюємо центр екрана
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::White;

            db = new DatabaseManager();

            Label^ lblLog = gcnew Label(); lblLog->Text = "Login:"; lblLog->Location = Point(30, 20);
            txtLogin = gcnew TextBox();
            txtLogin->Location = Point(30, 45);
            txtLogin->Width = 270;
            txtLogin->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            Label^ lblPass = gcnew Label(); lblPass->Text = "Password:"; lblPass->Location = Point(30, 90);
            txtPassword = gcnew TextBox();
            txtPassword->Location = Point(30, 115);
            txtPassword->Width = 270;
            txtPassword->UseSystemPasswordChar = true;
            txtPassword->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            Label^ lblLang = gcnew Label(); lblLang->Text = "Language:"; lblLang->Location = Point(30, 160);
            comboLang = gcnew ComboBox();
            comboLang->Location = Point(30, 185);
            comboLang->Width = 270;
            comboLang->DropDownStyle = ComboBoxStyle::DropDownList;
            comboLang->Items->AddRange(gcnew array<Object^>{ "English", "Deutsch", "Українська", "Русский" });
            comboLang->SelectedIndex = 2;
            comboLang->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            btnSave = gcnew Button();
            btnSave->Text = "REGISTER";
            btnSave->Location = Point(30, 250);
            btnSave->Size = System::Drawing::Size(270, 45);
            btnSave->BackColor = Color::DodgerBlue;
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Font = gcnew System::Drawing::Font("Segoe UI", 10, FontStyle::Bold);
            // Кнопка буде розширюватись разом із вікном
            btnSave->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right);

            btnSave->Click += gcnew EventHandler(this, &RegisterForm::OnSave);

            this->Controls->Add(lblLog); this->Controls->Add(txtLogin);
            this->Controls->Add(lblPass); this->Controls->Add(txtPassword);
            this->Controls->Add(lblLang); this->Controls->Add(comboLang);
            this->Controls->Add(btnSave);
        }

        ~RegisterForm() { delete db; }

    private:
        TextBox^ txtLogin, ^ txtPassword;
        ComboBox^ comboLang;
        Button^ btnSave;
        DatabaseManager* db;

        void OnSave(Object^ sender, EventArgs^ e) {
            if (String::IsNullOrWhiteSpace(txtLogin->Text) || String::IsNullOrWhiteSpace(txtPassword->Text)) {
                MessageBox::Show("Fill all fields!");
                return;
            }
            if (db->Register(marshal_as<std::string>(txtLogin->Text), marshal_as<std::string>(txtPassword->Text))) {
                MessageBox::Show("Account created!");
                this->Close();
            }
            else {
                MessageBox::Show("Login already exists!");
            }
        }
    };
}
