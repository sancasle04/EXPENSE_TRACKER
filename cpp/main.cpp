#include <iostream>
#include <string>
#include <sstream>
#include "Expense.h"
#include "ExpenseManager.h"
#include "Validation.h"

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

    if (!get_expense_input(expense))
        break;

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
