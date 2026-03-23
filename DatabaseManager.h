#pragma once
#include "sqlite3.h"

#pragma make_public(sqlite3)
#pragma make_public(sqlite3_stmt)

#include <string>
#include <vector>

struct Transaction {
    int id;
    std::string type;
    std::string category;
    double amount;
    std::string date;
};

class DatabaseManager {
private:
    sqlite3* db;

public:
    DatabaseManager() {
        sqlite3_open("budget.db", &db);

        std::string sql =
            "CREATE TABLE IF NOT EXISTS users(id INTEGER PRIMARY KEY, login TEXT, password TEXT);"
            "CREATE TABLE IF NOT EXISTS transactions(id INTEGER PRIMARY KEY, type TEXT, category TEXT, amount REAL, date TEXT);";

        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
    }

    ~DatabaseManager() {
        sqlite3_close(db);
    }

    bool Register(std::string login, std::string pass) {
        std::string sql = "INSERT INTO users(login,password) VALUES('" + login + "','" + pass + "');";
        return sqlite3_exec(db, sql.c_str(), 0, 0, 0) == SQLITE_OK;
    }

    bool Login(std::string login, std::string pass) {
        std::string sql = "SELECT * FROM users WHERE login='" + login + "' AND password='" + pass + "';";
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, 0);
        int res = sqlite3_step(stmt);
        sqlite3_finalize(stmt);

        return res == SQLITE_ROW;
    }

    void Add(std::string type, std::string category, double amount, std::string date) {
        std::string sql = "INSERT INTO transactions(type,category,amount,date) VALUES('" +
            type + "','" + category + "'," + std::to_string(amount) + ",'" + date + "');";

        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
    }

    void Delete(int id) {
        std::string sql = "DELETE FROM transactions WHERE id=" + std::to_string(id) + ";";
        sqlite3_exec(db, sql.c_str(), 0, 0, 0);
    }

    std::vector<Transaction> GetAll() {
        std::vector<Transaction> list;
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, "SELECT * FROM transactions;", -1, &stmt, 0);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            Transaction t;
            t.id = sqlite3_column_int(stmt, 0);
            t.type = (char*)sqlite3_column_text(stmt, 1);
            t.category = (char*)sqlite3_column_text(stmt, 2);
            t.amount = sqlite3_column_double(stmt, 3);
            t.date = (char*)sqlite3_column_text(stmt, 4);

            list.push_back(t);
        }

        sqlite3_finalize(stmt);
        return list;
    }

    double GetBalance() {
        double balance = 0;
        sqlite3_stmt* stmt;

        sqlite3_prepare_v2(db, "SELECT type, amount FROM transactions;", -1, &stmt, 0);

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            std::string type = (char*)sqlite3_column_text(stmt, 0);
            double amount = sqlite3_column_double(stmt, 1);

            if (type == "Income") balance += amount;
            else balance -= amount;
        }

        sqlite3_finalize(stmt);
        return balance;
    }
};