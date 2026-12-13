#pragma once
#include <string>
#include "Models.h"
#include "DynamicArray.h"
#include "LinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "HashMap.h"
#include "CategoryTree.h"

// All the application logic. The GUI only calls this class.
//   Array        -> expenses_ (kept sorted by id, binary search)
//   Linked list  -> history_ (doubly linked, newest first)
//   Stack        -> undo_
//   Queue        -> pending_ (pending / planned expenses)
//   Hash map     -> users_, category totals in reports
//   Tree         -> tree_ (categories)
//   Sorting      -> merge sort / insertion sort
//   Files        -> load() / save()
//
// The member functions are written in six files (one per feature):
//   ExpenseManager_Storage.cpp   constructor, load(), save(), log()
//   ExpenseManager_Accounts.cpp  register / login / roles / budget / delete user
//   ExpenseManager_Expenses.cpp  add / edit / delete / search / sort
//   ExpenseManager_Undo.cpp      undo
//   ExpenseManager_Pending.cpp   pending queue
//   ExpenseManager_Reports.cpp   reports, categories, history
class ExpenseManager {
public:
    explicit ExpenseManager(const std::string& dataDir);  


    bool registerUser(const std::string& name, const std::string& pass, std::string& err);
    bool login(const std::string& name, const std::string& pass, std::string& err);
    void logout();
    bool loggedIn() const { return !current_.empty(); }
    bool isAdmin() const;
    const std::string& currentUser() const { return current_; }
    double budget() const;
    void setBudget(double b);
    DynamicArray<User> users() const;                       
    bool deleteUser(const std::string& name, std::string& err);   

    bool addExpense(double amount, const std::string& category, const std::string& date,
                    const std::string& note, std::string& err);
    bool editExpense(int id, double amount, const std::string& category, const std::string& date,
                     const std::string& note, std::string& err);
    bool deleteExpense(int id, std::string& err);
    bool getExpense(int id, Expense& out) const;
   
    DynamicArray<Expense> search(const std::string& keyword, const std::string& category,
                                 const std::string& from, const std::string& to, int sortMode) const;

    
    bool canUndo() const { return !undo_.empty(); }
    bool undo(std::string& msg);

    
    bool addPending(double amount, const std::string& category, const std::string& note, std::string& err);
    DynamicArray<Expense> pendingForCurrent() const;        
    bool processNextPending(std::string& msg);             

   
    double monthTotal(const std::string& month) const;
    double rollupReport(const std::string& month, DynamicArray<ReportRow>& rows) const;
    DynamicArray<ReportRow> topCategories(const std::string& month, int n) const;

   
    const CategoryTree& categories() const { return tree_; }
    bool addCategory(const std::string& parent, const std::string& name, std::string& err);

   
    DynamicArray<HistoryEntry> history() const;            

    void save() const;

private:
    std::string dir_;
    std::string current_;
    int nextId_;
    DynamicArray<Expense> expenses_;
    HashMap<User> users_;
    CategoryTree tree_;
    Stack<UndoAction> undo_;
    Queue<Expense> pending_;
    DoublyLinkedList<HistoryEntry> history_;

    void load();
    void log(const std::string& text);
    int indexOfId(int id) const;
    void insertSorted(const Expense& e);
    bool canModify(const Expense& e) const;
    bool validate(double amount, const std::string& category, const std::string& date,
                  bool needDate, std::string& err) const;
    void buildTotals(const std::string& month, HashMap<double>& totals) const;
};
