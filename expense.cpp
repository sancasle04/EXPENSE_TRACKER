
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <cstddef>
#include <limits>
#include <fstream>
#include <chrono>
#include <cctype>

// ==========================================
// INPUT VALIDATION
// ==========================================

int cin_check(const std::string& choicechecker)
{
    std::stringstream ss(choicechecker);
    int cin_value = 0;

    if (!(ss >> cin_value) || (ss >> std::ws, !ss.eof()))
    {
        return 0;
    }

    return cin_value;
}

bool is_valid_date(const std::string& date)
{
    if (date.size() != 10 || date[4] != '-' || date[7] != '-')
    {
        return false;
    }

    for (std::size_t i = 0; i < date.size(); i++)
    {
        if (i == 4 || i == 7)
            continue;

        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }

    auto today = std::chrono::floor<std::chrono::days>(
        std::chrono::system_clock::now()
    );

    auto current_date = std::chrono::year_month_day{today};

    try
    {
        int year = std::stoi(date.substr(0, 4));
        int month = std::stoi(date.substr(5, 2));
        int day = std::stoi(date.substr(8, 2));

        std::chrono::year_month_day d{
            std::chrono::year{year},
            std::chrono::month{static_cast<unsigned>(month)},
            std::chrono::day{static_cast<unsigned>(day)}
        };

        if (!d.ok())
            return false;

        if (current_date < d)
            return false;

        return true;
    }
    catch (const std::exception&)
    {
        return false;
    }
}

// ==========================================
// EXPENSE CLASS
// ==========================================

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

    int getId() const
    {
        return id;
    }

    std::string getDate() const
    {
        return date;
    }

    double getAmount() const
    {
        return amount;
    }

    std::string getCategory() const
    {
        return category;
    }

    std::string getDescription() const
    {
        return description;
    }

    // Setters

    void setId(int set_id)
    {
        id = set_id;
    }

    void setDate(std::string inputDate)
    {
        date = inputDate;
    }

    void setAmount(double value)
    {
        if (value > 0)
        {
            amount = value;
        }
    }

    void setCategory(std::string inputCategory)
    {
        category = inputCategory;
    }

    void setDescription(std::string inputDescription)
    {
        description = inputDescription;
    }

    // Constructors

    Expense()
    {
        amount = 0;
        id = 0;
    }

    Expense(int inputId, double inputAmount)
    {
        amount = 0;
        setAmount(inputAmount);
        setId(inputId);
    }
};

// ==========================================
// EXPENSE MANAGER CLASS
// ==========================================

class ExpenseManager
{
private:
    std::vector<Expense> expenses;

public:

    // Add expense

    void add_expense(const Expense& expense)
    {
        expenses.push_back(expense);
    }

    // Save expenses to file

    void saveto_file()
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

    int load_from_file()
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

        std::getline(file, header);
        std::getline(file, metadata);

        while (std::getline(file, line))
        {
            Expense expense;
            std::stringstream ss(line);
            std::string field;

            // Read ID

            std::getline(ss, field, '|');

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

            if (pos != field.length())
                continue;

            if (id <= 0)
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

            ss >> std::ws;
            std::getline(ss, field, '|');

            if (!is_valid_date(field))
            {
                std::cout << "INVALID DATE\n";
                continue;
            }

            expense.setDate(field);

            // Read amount

            ss >> std::ws;
            std::getline(ss, field, '|');

            double amount;

            try
            {
                amount = std::stod(field, &pos);
            }
            catch (const std::exception&)
            {
                continue;
            }

            if (pos != field.length())
                continue;

            if (amount <= 0)
                continue;

            expense.setAmount(amount);

            // Read category

            ss >> std::ws;
            std::getline(ss, field, '|');

            if (field.empty())
                continue;

            expense.setCategory(field);

            // Read description

            ss >> std::ws;
            std::getline(ss, field, '|');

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

    void display_expense() const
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

    void searchIds(int id)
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

    void deleteIds(int id)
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

    void updateIds(int id)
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

    void expenses_stat() const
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
};

// ==========================================
// MAIN FUNCTION
// ==========================================

int main()
{
    ExpenseManager manager;

    std::string choicestream;
    int choice = 0;

    int next_id = manager.load_from_file();

    bool state = true;

    while (state)
    {
        std::cout << "\n========== EXPENSE TRACKER ==========\n";
        std::cout << "1. Add Expense\n";
        std::cout << "2. Display Expenses\n";
        std::cout << "3. Search by ID\n";
        std::cout << "4. Delete by ID\n";
        std::cout << "5. Update by ID\n";
        std::cout << "6. Exit\n";
        std::cout << "7. Expense Statistics\n";
        std::cout << "Choice: ";

        if (!std::getline(std::cin, choicestream))
        {
            std::cout << "INPUT CLOSED\nEXITING...\n";
            break;
        }

        choice = cin_check(choicestream);

        if (!choice)
            continue;

        switch (choice)
        {
            // ==================================
            // 1. ADD EXPENSE
            // ==================================

            case 1:
            {
                Expense expense{};
                expense.setId(next_id);

                std::string date_input;

                std::cout << "Enter date (YYYY-MM-DD): ";

                if (!std::getline(std::cin, date_input))
                    break;

                if (!is_valid_date(date_input))
                {
                    std::cout << "INVALID DATE FORMAT [YYYY-MM-DD]\n";
                    continue;
                }

                expense.setDate(date_input);

                // Amount

                std::string amount_input;
                double amount_value = 0;

                std::cout << "Enter amount: ";

                if (!std::getline(std::cin, amount_input))
                    break;

                std::stringstream amount_stream(amount_input);

                if (!(amount_stream >> amount_value) ||
                    (amount_stream >> std::ws, !amount_stream.eof()))
                {
                    std::cout << "INVALID AMOUNT\n";
                    break;
                }

                if (amount_value <= 0)
                {
                    std::cout << "AMOUNT MUST BE GREATER THAN ZERO\n";
                    break;
                }

                expense.setAmount(amount_value);

                // Category

                std::string category_input;

                std::cout << "Enter Category: ";

                if (!std::getline(std::cin, category_input))
                    break;

                if (category_input.empty())
                {
                    std::cout << "CATEGORY CANNOT BE EMPTY\n";
                    break;
                }

                expense.setCategory(category_input);

                // Description

                std::string description_input;

                std::cout << "Enter Description: ";

                if (!std::getline(std::cin, description_input))
                    break;

                if (description_input.empty())
                {
                    std::cout << "DESCRIPTION CANNOT BE EMPTY\n";
                    break;
                }

                expense.setDescription(description_input);

                manager.add_expense(expense);
                manager.saveto_file();

                next_id++;

                std::cout << "Expense added successfully!\n";
                break;
            }

            // ==================================
            // 2. DISPLAY EXPENSES
            // ==================================

            case 2:
            {
                manager.display_expense();
                break;
            }

            // ==================================
            // 3. SEARCH BY ID
            // ==================================

            case 3:
            {
                std::string id;
                std::cout << "Enter ID of the expense: ";

                if (!std::getline(std::cin, id))
                    break;

                int id_topass = cin_check(id);

                if (id_topass <= 0)
                {
                    std::cout << "INVALID ID\n";
                    break;
                }

                manager.searchIds(id_topass);
                break;
            }

            // ==================================
            // 4. DELETE BY ID
            // ==================================

            case 4:
            {
                std::string id;
                std::cout << "Enter ID to delete: ";

                if (!std::getline(std::cin, id))
                    break;

                int id_topass = cin_check(id);

                if (id_topass <= 0)
                {
                    std::cout << "INVALID ID\n";
                    break;
                }

                manager.deleteIds(id_topass);
                manager.saveto_file();
                break;
            }

            // ==================================
            // 5. UPDATE BY ID
            // ==================================

            case 5:
            {
                std::string id;
                std::cout << "ENTER THE ID: ";

                if (!std::getline(std::cin, id))
                    break;

                int id_topass = cin_check(id);

                if (id_topass <= 0)
                {
                    std::cout << "INVALID ID\n";
                    break;
                }

                manager.updateIds(id_topass);
                manager.saveto_file();
                break;
            }

            // ==================================
            // 6. EXIT
            // ==================================

            case 6:
            {
                std::cout << "EXITING\n";
                state = false;
                break;
            }

            // ==================================
            // 7. EXPENSE STATISTICS
            // ==================================

            case 7:
            {
                manager.expenses_stat();
                break;
            }

            default:
            {
                std::cout << "INVALID CHOICE\n";
                break;
            }
        }
    }

    return 0;
}
