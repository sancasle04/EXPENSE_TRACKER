#include "ExpenseManager.h"
#include "Validation.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <unordered_set>
#include <exception>
#include <cstddef>

// Add expense

void ExpenseManager::add_expense(const Expense& expense)
{
    expenses.push_back(expense);
}

// Save expenses to file

void ExpenseManager::saveto_file()
{
    std::ofstream file("expense.txt", std::ios::out);

    if (!file.is_open())
    {
        std::cout << "ERROR OPENING FILE\n";
        return;
    }

    file << "EXPENSE_TRACKER\n";
    file << "ID  |  DATE  |  AMOUNT  | CATEGORY  | DESCRIPTION\n";

    for (const Expense& expense : expenses)
    {
        file << expense.getId() << "| "
             << expense.getDate() << "| "
             << expense.getAmount() << "| "
             << expense.getCategory() << "| "
             << expense.getDescription() << "\n";
    }

    file.close();
}

// Load expenses from file

int ExpenseManager::load_from_file()
{
    expenses.clear();

    int max_id = 0;

    std::string header;
    std::string metadata;
    std::string line;

    std::ifstream file("expense.txt");

    if (!file.is_open())
    {
        std::cout << "FILE CANNOT BE OPENED\n";
        return 1;
    }

    // Validate file header

    if (!std::getline(file, header) || !std::getline(file, metadata))
    {
        std::cout << "INVALID FILE FORMAT\n";
        return 1;
    }

    if (header != "EXPENSE_TRACKER")
    {
        std::cout << "INVALID FILE HEADER\n";
        return 1;
    }

    // Read expense records

    while (std::getline(file, line))
    {
        Expense expense;
        std::stringstream ss(line);
        std::string field;

        // Read ID

        if (!std::getline(ss, field, '|'))
            continue;

        int id;
        std::size_t pos;

        try
        {
            id = std::stoi(field, &pos);
        }
        catch (const std::exception&)
        {
            continue;
        }

        if (pos != field.length() || id <= 0)
            continue;

        // Check duplicate ID

        bool duplicate = false;

        for (const Expense& ee : expenses)
        {
            if (ee.getId() == id)
            {
                duplicate = true;
                break;
            }
        }

        if (duplicate)
            continue;

        expense.setId(id);

        // Read date

        if (!std::getline(ss >> std::ws, field, '|'))
            continue;

        if (!is_valid_date(field))
            continue;

        expense.setDate(field);

        // Read amount

        if (!std::getline(ss >> std::ws, field, '|'))
            continue;

        double amount;

        try
        {
            amount = std::stod(field, &pos);
        }
        catch (const std::exception&)
        {
            continue;
        }

        if (pos != field.length() || amount <= 0)
            continue;

        expense.setAmount(amount);

        // Read category

        if (!std::getline(ss >> std::ws, field, '|'))
            continue;

        if (field.empty())
            continue;

        expense.setCategory(field);

        // Read description

        if (!std::getline(ss >> std::ws, field, '|'))
            continue;

        if (field.empty())
            continue;

        expense.setDescription(field);

        // Check for extra data

        ss >> std::ws;

        if (ss.peek() != std::char_traits<char>::eof())
            continue;

        // Store valid expense

        expenses.push_back(expense);

        if (id > max_id)
            max_id = id;
    }

    return max_id + 1;
}

// Display all expenses

void ExpenseManager::display_expense() const
{
    if (expenses.empty())
    {
        std::cout << "EMPTY LIST\n";
        return;
    }

    for (const Expense& ee : expenses)
    {
        std::cout << "\nID: " << ee.getId();
        std::cout << "\nDate: " << ee.getDate();
        std::cout << "\nAmount: " << ee.getAmount();
        std::cout << "\nCategory: " << ee.getCategory();
        std::cout << "\nDescription: " << ee.getDescription();
        std::cout << "\n-----------------------------\n";
    }
}

// Search expense by ID

void ExpenseManager::searchIds(int id)
{
    if (expenses.empty())
    {
        std::cout << "EMPTY LIST\n";
        return;
    }

    bool found = false;

    for (const Expense& ee : expenses)
    {
        if (id == ee.getId())
        {
            std::cout << "\nID: " << ee.getId();
            std::cout << "\nDate: " << ee.getDate();
            std::cout << "\nAmount: " << ee.getAmount();
            std::cout << "\nCategory: " << ee.getCategory();
            std::cout << "\nDescription: " << ee.getDescription();
            std::cout << "\n-----------------------------\n";

            found = true;
            break;
        }
    }

    if (!found)
    {
        std::cout << "EXPENSE NOT FOUND\n";
    }
}

// Delete expense by ID

void ExpenseManager::deleteIds(int id)
{
    if (expenses.empty())
    {
        std::cout << "EMPTY LIST\n";
        return;
    }

    bool found = false;

    for (std::size_t i = 0; i < expenses.size(); i++)
    {
        if (id == expenses[i].getId())
        {
            expenses.erase(expenses.begin() + i);

            std::cout << "EXPENSE DELETED SUCCESSFULLY\n";

            found = true;
            break;
        }
    }

    if (!found)
    {
        std::cout << "ID NOT FOUND\n";
    }
}

// Update expense by ID

void ExpenseManager::updateIds(int id)
{
    if (expenses.empty())
    {
        std::cout << "EMPTY LIST\n";
        return;
    }

    std::size_t i = 0;

    for (i = 0; i < expenses.size(); i++)
    {
        if (id == expenses[i].getId())
        {
            // Temporary variables

            std::string date_new;
            std::string category_new;
            std::string description_new;
            std::string amount_input;

            double amount_new = 0;

            // Collect new date

            while (true)
            {
                std::cout << "NEW DATE (YYYY-MM-DD): ";

                if (!std::getline(std::cin, date_new))
                {
                    std::cout << "\nINPUT CLOSED\n";
                    return;
                }

                if (!is_valid_date(date_new))
                {
                    std::cout << "INVALID DATE. TRY AGAIN.\n";
                    continue;
                }

                break;
            }

            // Collect and validate amount

            while (true)
            {
                std::cout << "NEW AMOUNT: ";

                if (!std::getline(std::cin, amount_input))
                {
                    std::cout << "\nINPUT CLOSED\n";
                    return;
                }

                std::stringstream amount_stream(amount_input);

                if (!(amount_stream >> amount_new) ||
                    (amount_stream >> std::ws, !amount_stream.eof()))
                {
                    std::cout << "INVALID AMOUNT\n";
                    continue;
                }

                if (amount_new <= 0)
                {
                    std::cout << "AMOUNT MUST BE GREATER THAN ZERO\n";
                    continue;
                }

                break;
            }

            // Collect category

            while (true)
            {
                std::cout << "NEW CATEGORY: ";

                if (!std::getline(std::cin, category_new))
                {
                    std::cout << "\nINPUT CLOSED\n";
                    return;
                }

                if (category_new.empty())
                {
                    std::cout << "CATEGORY CANNOT BE EMPTY. TRY AGAIN.\n";
                    continue;
                }

                break;
            }

            // Collect description

            while (true)
            {
                std::cout << "NEW DESCRIPTION: ";

                if (!std::getline(std::cin, description_new))
                {
                    std::cout << "\nINPUT CLOSED\n";
                    return;
                }

                if (description_new.empty())
                {
                    std::cout << "DESCRIPTION CANNOT BE EMPTY. TRY AGAIN.\n";
                    continue;
                }

                break;
            }

            // Commit update after successful input

            expenses[i].setDate(date_new);
            expenses[i].setAmount(amount_new);
            expenses[i].setCategory(category_new);
            expenses[i].setDescription(description_new);

            std::cout << "EXPENSE UPDATED SUCCESSFULLY!\n";
            return;
        }
    }

    if (i == expenses.size())
    {
        std::cout << "NO SUCH ID\n";
    }
}

// Display expense statistics

void ExpenseManager::expenses_stat() const
{
    if (expenses.empty())
    {
        std::cout << "NO EXPENSES RECORDED.\n";
        return;
    }

    double total = 0;
    double highest = expenses[0].getAmount();
    double lowest = expenses[0].getAmount();

    std::unordered_set<std::string> categories;

    // Calculate total, highest, lowest and unique categories

    for (const Expense& ee : expenses)
    {
        double amount = ee.getAmount();

        total += amount;

        if (amount > highest)
            highest = amount;

        if (amount < lowest)
            lowest = amount;

        categories.insert(ee.getCategory());
    }

    double average = total / expenses.size();

    // Display general statistics

    std::cout << "\n========== EXPENSE STATISTICS ==========\n";

    std::cout << "Total Spending: " << total << '\n';
    std::cout << "Average Expense: " << average << '\n';
    std::cout << "Highest Expense: " << highest << '\n';
    std::cout << "Lowest Expense: " << lowest << '\n';
    std::cout << "Unique Categories: " << categories.size() << '\n';

    // Calculate category-wise spending

    std::cout << "\n========== CATEGORY-WISE SPENDING ==========\n";

    for (const std::string& category : categories)
    {
        double category_total = 0;

        for (const Expense& ee : expenses)
        {
            if (ee.getCategory() == category)
            {
                category_total += ee.getAmount();
            }
        }

        std::cout << category << ": " << category_total << '\n';
    }

    std::cout << "===========================================\n";
}
