#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>

class Expense
{
private:
    int id;
    std::string date;
    double amount;
    std::string category;
    std::string description;

public:
    // Getters

    int getId() const;
    std::string getDate() const;
    double getAmount() const;
    std::string getCategory() const;
    std::string getDescription() const;

    // Setters

    void setId(int set_id);
    void setDate(std::string inputDate);
    void setAmount(double value);
    void setCategory(std::string inputCategory);
    void setDescription(std::string inputDescription);

    // Constructors

    Expense();
    Expense(int inputId, double inputAmount);
};

#endif
