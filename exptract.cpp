#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <cstddef>
#include <limits>

struct Expense
{
    int id;
    std::string date;
    double amount;
    std::string category;
    std::string description;
};
int cin_check(std::string& choicestream)
{
	int choices = 0;
	std::stringstream cinchecker(choicestream);
	if(!(cinchecker >> choices) ||
          (cinchecker >> std::ws, !cinchecker.eof()))
	{
		std::cout<<"INVALID I/P";
		return 0;
	}
	else{
	return choices;
}}

int main()
{
    std::vector<Expense> expenses;

    std::string choicestream;
    int choice = 0;
    int next_id = 1;

    while (true)
    {
        std::cout << "\n========== EXPENSE TRACKER ==========\n";
        std::cout << "1. Add Expense\n";
        std::cout << "2. Display Expenses\n";
        std::cout << "3. Search by ID\n";
        std::cout << "4. Delete by ID\n";
        std::cout << "5. Exit\n";
        std::cout << "6. Expense Statistics\n";
        std::cout << "Choice: ";

        std::getline(std::cin,choicestream);
	    choice = cin_check(choicestream);
	    if (!choice){continue;}
		

        switch (choice)
        {
            // ==================================
            // 1. ADD EXPENSE
            // ==================================

            case 1:
            {
                Expense expense{};

                expense.id = next_id;

                std::cout << "Enter date: ";
                std::cin >> expense.date;

                std::cout << "Enter amount: ";

                std::string amount_input;
                std::cin >> amount_input;

                std::stringstream amount_stream(amount_input);

                if (!(amount_stream >> expense.amount) ||
                    (amount_stream >> std::ws, !amount_stream.eof()))
                {
                    std::cout << "INVALID AMOUNT\n";
                    break;
                }

                if (expense.amount <= 0)
                {
                    std::cout << "AMOUNT MUST BE GREATER THAN ZERO\n";
                    break;
                }

                std::cout << "Enter category: ";
                std::cin >> expense.category;

                std::cout << "Enter description: ";
                std::cin >> expense.description;

                expenses.push_back(expense);

                next_id++;

                std::cout << "Expense added successfully!\n";

                break;
            }

            // ==================================
            // 2. DISPLAY EXPENSES
            // ==================================

            case 2:
            {
                if (expenses.empty())
                {
                    std::cout << "No expenses found!\n";
                    break;
                }

                for (const Expense& ee : expenses)
                {
                    std::cout << "\nID: " << ee.id;
                    std::cout << "\nDate: " << ee.date;
                    std::cout << "\nAmount: " << ee.amount;
                    std::cout << "\nCategory: " << ee.category;
                    std::cout << "\nDescription: " << ee.description;
                    std::cout << "\n-----------------------------\n";
                }

                break;
            }

            // ==================================
            // 3. SEARCH BY ID
            // ==================================

            case 3:
            {
                if (expenses.empty())
                {
                    std::cout << "No expenses found!\n";
                    break;
                }

                int id;

                std::cout << "Enter ID of the expense: ";
                std::cin >> id;

                bool found = false;

                for (const Expense& ee : expenses)
                {
                    if (id == ee.id)
                    {
                        std::cout << "\nID: " << ee.id;
                        std::cout << "\nDate: " << ee.date;
                        std::cout << "\nAmount: " << ee.amount;
                        std::cout << "\nCategory: " << ee.category;
                        std::cout << "\nDescription: " << ee.description;
                        std::cout << "\n-----------------------------\n";

                        found = true;
                        break;
                    }
                }

                if (!found)
                {
                    std::cout << "EXPENSE NOT FOUND\n";
                }

                break;
            }

            case 4:
            {
                if (expenses.empty())
                {
                    std::cout << "No expenses found!\n";
                    break;
                }

                int id;

                std::cout << "Enter ID to delete: ";
                std::cin >> id;

                bool found = false;

                for (std::size_t i = 0; i < expenses.size(); i++)
                {
                    if (id == expenses[i].id)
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

                break;
            }

            case 5:
            {
                std::cout << "Goodbye!\n";
                return 0;
            }
            case 6:
            {
                if (expenses.empty())
                {
                    std::cout << "NO EXPENSES AVAILABLE!\n";
                    break;
                }

                int choice_submenu;

                while (true)
                {
                    std::cout << "\n========== EXPENSE STATISTICS ==========\n";
                    std::cout << "1. Total Expenses\n";
                    std::cout << "2. Average Expense\n";
                    std::cout << "3. Highest Expense\n";
                    std::cout << "4. Lowest Expense\n";
                    std::cout << "5. Category Count\n";
                    std::cout << "6. Total Spending by Category\n";
                    std::cout << "7. Back to Main Menu\n";

                    std::cout << "Enter choice: ";
                    std::cin >> choice_submenu;

                    if (choice_submenu == 7)
                    {
                        break;
                    }
                    double total = 0;

                    for (std::size_t i = 0; i < expenses.size(); i++)
                    {
                        total += expenses[i].amount;
                    }


                    double avg = total / expenses.size();


                    double highest = expenses[0].amount;
                    double lowest = expenses[0].amount;

                    for (std::size_t i = 1; i < expenses.size(); i++)
                    {
                        if (expenses[i].amount > highest)
                        {
                            highest = expenses[i].amount;
                        }

                        if (expenses[i].amount < lowest)
                        {
                            lowest = expenses[i].amount;
                        }
                    }

                  

                    std::unordered_set<std::string> cc;

                    for (std::size_t i = 0; i < expenses.size(); i++)
                    {
                        cc.insert(expenses[i].category);
                    }

                   
                    switch (choice_submenu)
                    {
                    

                        case 1:
                        {
                            std::cout << "Total Expenses: " << total << "\n";
                            break;
                        }

                      

                        case 2:
                        {
                            std::cout << "Average Expense: " << avg << "\n";
                            break;
                        }

                    

                        case 3:
                        {
                            std::cout << "Highest Expense: " << highest << "\n";
                            break;
                        }

                      

                        case 4:
                        {
                            std::cout << "Lowest Expense: " << lowest << "\n";
                            break;
                        }

                        case 5:
                        {
                            std::cout << "Category Count: " << cc.size() << "\n";
                            break;
                        }

                        case 6:
                        {
                            std::cout << "\nCategory\tTotal Spending\n";
                            std::cout << "-----------------------------\n";

                            for (const std::string& cy : cc)
                            {
                                double value = 0;

                                for (std::size_t i = 0; i < expenses.size(); i++)
                                {
                                    if (cy == expenses[i].category)
                                    {
                                        value += expenses[i].amount;
                                    }
                                }

                                std::cout << cy << "\t\t" << value << "\n";
                            }

                            break;
                        }

                        default:
                        {
                            std::cout << "INVALID SUBMENU CHOICE!\n";
                            break;
                        }
                    }
                }

                break;
            }

            default:
            {
                std::cout << "INVALID CHOICE!\n";
                break;
            }
        }
    }

    return 0;
}

