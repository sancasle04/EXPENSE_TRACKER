#include "Validation.h"
#include <chrono>
#include <cctype>
#include <sstream>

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

bool get_expense_input(Expense& expense)
{
    // Date
    std::string date_input;

    while (true)
    {
        std::cout << "Enter date (YYYY-MM-DD): ";

        if (!std::getline(std::cin, date_input))
            return false;

        if (!is_valid_date(date_input))
        {
            std::cout << "INVALID DATE FORMAT [YYYY-MM-DD]\n";
            continue;
        }

        expense.setDate(date_input);
        break;
    }

    // Amount
    std::string amount_input;
    double amount_value = 0;

    while (true)
    {
        std::cout << "Enter amount: ";

        if (!std::getline(std::cin, amount_input))
            return false;

        std::stringstream amount_stream(amount_input);

        if (!(amount_stream >> amount_value) ||
            (amount_stream >> std::ws, !amount_stream.eof()))
        {
            std::cout << "INVALID AMOUNT\n";
            continue;
        }

        if (amount_value <= 0)
        {
            std::cout << "AMOUNT MUST BE GREATER THAN ZERO\n";
            continue;
        }

        expense.setAmount(amount_value);
        break;
    }

    // Category
    std::string category_input;

    while (true)
    {
        std::cout << "Enter Category: ";

        if (!std::getline(std::cin, category_input))
            return false;

        if (category_input.empty())
        {
            std::cout << "CATEGORY CANNOT BE EMPTY\n";
            continue;
        }

        expense.setCategory(category_input);
        break;
    }

    // Description
    std::string description_input;

    while (true)
    {
        std::cout << "Enter Description: ";

        if (!std::getline(std::cin, description_input))
            return false;

        if (description_input.empty())
        {
            std::cout << "DESCRIPTION CANNOT BE EMPTY\n";
            continue;
        }

        expense.setDescription(description_input);
        break;
    }

    return true;
}


