#pragma once
#include "DatabaseManager.h"
#include <msclr/marshal_cppstd.h>

// Âèð³øåííÿ ïîïåðåäæåíü ùîäî SQLite
#pragma make_public(sqlite3)
#pragma make_public(sqlite3_stmt)

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace msclr::interop;

namespace SmartBudgetManager {

    public ref class MainForm : public Form {
    private:
        Panel^ pnlSidebar, ^ pnlHeader;
        Label^ lblLogo, ^ lblBalance;
        Button^ btnAdd, ^ btnDelete;
        DataGridView^ grid;
        ComboBox^ comboType, ^ comboCategory;
        TextBox^ txtAmount;
        DatabaseManager* db;

    public:
        MainForm() {
            this->Text = "Smart Budget Manager";
            this->Size = System::Drawing::Size(900, 600);
            this->StartPosition = FormStartPosition::CenterScreen;
            this->BackColor = Color::WhiteSmoke;
            db = new DatabaseManager();

            // --- Äèçàéí (Sidebar) ---
            pnlSidebar = gcnew Panel();
            pnlSidebar->Dock = DockStyle::Left;
            pnlSidebar->Width = 200;
            pnlSidebar->BackColor = Color::FromArgb(45, 52, 71);

            lblLogo = gcnew Label();
            lblLogo->Text = "BUDGET";
            lblLogo->ForeColor = Color::White;
            lblLogo->Font = gcnew System::Drawing::Font("Segoe UI", 16, FontStyle::Bold);
            lblLogo->Location = Point(20, 20); lblLogo->AutoSize = true;
            pnlSidebar->Controls->Add(lblLogo);

            // --- Äèçàéí (Header) ---
            pnlHeader = gcnew Panel();
            pnlHeader->Dock = DockStyle::Top;
            pnlHeader->Height = 60;
            pnlHeader->BackColor = Color::White;

            lblBalance = gcnew Label();
            lblBalance->Font = gcnew System::Drawing::Font("Segoe UI", 14, FontStyle::Bold);
            lblBalance->Location = Point(20, 15); lblBalance->AutoSize = true;
            pnlHeader->Controls->Add(lblBalance);

            // --- Òàáëèöÿ ---
            grid = gcnew DataGridView();
            grid->Location = Point(220, 80);
            grid->Size = System::Drawing::Size(640, 350);
            grid->BackgroundColor = Color::White;
            grid->RowHeadersVisible = false;
            grid->AllowUserToAddRows = false;
            grid->ReadOnly = true;
            grid->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
            grid->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;

            grid->ColumnCount = 5;
            // ÂÈÏÐÀÂËÅÍÎ: Äîäàíî ³íäåêñè äëÿ íàçâ êîëîíîê
            grid->Columns[0]->Name = "ID"; grid->Columns[0]->Width = 40;
            grid->Columns[1]->Name = "Type";
            grid->Columns[2]->Name = "Category";
            grid->Columns[3]->Name = "Amount";
            grid->Columns[4]->Name = "Date";

            // --- Åëåìåíòè äîäàâàííÿ ---
            comboType = gcnew ComboBox();
            comboType->Items->AddRange(gcnew array<Object^>{ "Income", "Expense" });
            comboType->Location = Point(220, 450);
            comboType->DropDownStyle = ComboBoxStyle::DropDownList;

            comboCategory = gcnew ComboBox();
            comboCategory->Items->AddRange(gcnew array<Object^>{ "Food", "Salary", "Transport", "Other" });
            comboCategory->Location = Point(350, 450);

            txtAmount = gcnew TextBox();
            txtAmount->Location = Point(480, 450);

            btnAdd = gcnew Button();
            btnAdd->Text = "ADD";
            btnAdd->Location = Point(600, 448);
            btnAdd->Size = System::Drawing::Size(100, 30);
            btnAdd->Click += gcnew EventHandler(this, &MainForm::OnAdd);

            btnDelete = gcnew Button();
            btnDelete->Text = "DELETE";
            btnDelete->Location = Point(710, 448);
            btnDelete->Size = System::Drawing::Size(100, 30);
            btnDelete->Click += gcnew EventHandler(this, &MainForm::OnDelete);

            this->Controls->Add(grid);
            this->Controls->Add(comboType);
            this->Controls->Add(comboCategory);
            this->Controls->Add(txtAmount);
            this->Controls->Add(btnAdd);
            this->Controls->Add(btnDelete);
            this->Controls->Add(pnlHeader);
            this->Controls->Add(pnlSidebar);
            this->Text = "Smart Budget Manager";
            this->Size = System::Drawing::Size(1000, 650);
            this->StartPosition = FormStartPosition::CenterScreen; // ÖÅÍÒÐ ÅÊÐÀÍÀ
            this->BackColor = Color::FromArgb(240, 242, 245);
            db = new DatabaseManager();

            // ... òâ³é êîä ñòâîðåííÿ åëåìåíò³â ...

            // ÏÐÈÂ'ßÇÊÀ ÒÀÁËÈÖ² (âîíà áóäå ðîçøèðþâàòèñü ó âñ³ áîêè)
            grid->Anchor = (AnchorStyles)(AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right);

            // ÏÐÈÂ'ßÇÊÀ ÅËÅÌÅÍÒ²Â ÂÂÎÄÓ ÒÀ ÊÍÎÏÎÊ ÄÎ ÍÈÇÓ
            comboType->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            comboCategory->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            txtAmount->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            btnAdd->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            btnDelete->Anchor = (AnchorStyles)(AnchorStyles::Bottom | AnchorStyles::Left);
            LoadData();
        }

        void LoadData() {
    grid->Rows->Clear();
    auto list = db->GetAll();

    for (auto t : list) {
        // Äîáàâëÿåì ñòðîêó è ïîëó÷àåì å¸ íîìåð â ïåðåìåííóþ n
        int n = grid->Rows->Add(
            t.id, 
            gcnew String(t.type.c_str()), 
            gcnew String(t.category.c_str()), 
            t.amount.ToString("F2"), 
            gcnew String(t.date.c_str())
        );
    }

    double bal = db->GetBalance();
    lblBalance->Text = "Balance: " + bal.ToString("F2") + " UAH";
    lblBalance->ForeColor = (bal >= 0) ? Color::Green : Color::Red;
}


        void OnAdd(Object^ sender, EventArgs^ e) {
            double am;
            if (!Double::TryParse(txtAmount->Text, am)) return;

            std::string type = marshal_as<std::string>(comboType->Text);
            std::string cat = marshal_as<std::string>(comboCategory->Text);

            db->Add(type, cat, am, "2026-03-23");
            txtAmount->Clear();
            LoadData();
        }

        void OnDelete(Object^ sender, EventArgs^ e) {
            if (grid->CurrentRow == nullptr) return;
            int id = Convert::ToInt32(grid->CurrentRow->Cells[0]->Value);
            db->Delete(id);
            LoadData();
        }

        ~MainForm() { delete db; }
    };
}
