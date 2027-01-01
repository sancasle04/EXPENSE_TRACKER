#include "Expense.h"

int Expense::getId() const
{return id;}

std::string Expense::getDate() const
{return date;}

double Expense::getAmount() const
{return amount;}

std::string Expense::getCategory() const
{return category;}

std::string Expense::getDescription() const
{return description;}

// Setters

void Expense::setId(int set_id)
{
    id = set_id;
}

void Expense::setDate(std::string inputDate)
{date = inputDate;}

void Expense::setAmount(double value)
{if (value > 0)
    {amount = value;}}

void Expense::setCategory(std::string inputCategory)
{category = inputCategory;}

void Expense::setDescription(std::string inputDescription)
{description = inputDescription;}

// Constructors

Expense::Expense()
{amount = 0;
    id = 0;}

Expense::Expense(int inputId, double inputAmount)
{amount = 0;
 setAmount(inputAmount);
 setId(inputId);}
