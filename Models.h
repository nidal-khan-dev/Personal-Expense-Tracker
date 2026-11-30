#pragma once
#include <string>

struct Expense {
    int id = 0;
    double amount = 0;
    std::string category;
    std::string date;   
    std::string note;
    std::string owner;
};

struct User {
    std::string username;
    std::string passHash;
    bool isAdmin = false;
    double budget = 0;  
};

struct HistoryEntry {
    std::string time, owner, text;
};


struct UndoAction {
    enum Type { Add, Delete, Edit };
    Type type = Add;
    Expense before;   
    Expense after;    
};

struct ReportRow {
    std::string name;
    int depth = 0;
    double amount = 0;
};
