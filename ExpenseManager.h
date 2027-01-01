#ifndef EXPENSE_MANAGER_H
#define EXPENSE_MANAGER_H

#include <vector>
#include <string>

#include "Expense.h"

class ExpenseManager
{
private:
    std::vector<Expense> expenses;

public:
    void add_expense(const Expense& expense);
    void saveto_file();
    int load_from_file();

    void display_expense() const;
    void searchIds(int id);
    void deleteIds(int id);
    void updateIds(int id);

    void expenses_stat() const;
};

#endif
