
#include <iostream>
#include <string>
#include <sstream>
#include <limits>

struct Expense {
    int id;
    std::string date;
    double amount;
    std::string category;
    std::string description;
};

int main() {
    bool has_expense = false;
    Expense expense{};
    int choice = 0;
    int next_id = 1;

    while (true) {
        std::cout << "\n--- EXPENSE TRACKER ---\n";
        std::cout << "1. Add Expense\n";
        std::cout << "2. Display Expense\n";
        std::cout << "3. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        switch (choice) {
            case 1: {
                expense.id = next_id;

                std::cout << "Enter date: ";
                std::cin >> expense.date;

                std::cout << "Enter amount: ";
                std::string amount_input;
                std::cin >> amount_input;

                std::stringstream amount_stream(amount_input);

                if (!(amount_stream >> expense.amount) || // attempts to extract a double sucess 1
                    (amount_stream >> std::ws, !amount_stream.eof())) {//executes 1st then 2nd
                    std::cout << "INVALID AMOUNT\n";
                    break;
                }

                if (expense.amount <= 0) {
                    std::cout << "NEGATIVE AMOUNT NOT ALLOWED\n";
                    break;
                }

                std::cout << "Enter category: ";
                std::cin >> expense.category;

                std::cout << "Enter description: ";
                std::cin >> expense.description;

                has_expense = true;
                next_id++;

                std::cout << "Expense added successfully!\n";
                break;
            }

            case 2: {
                if (!has_expense) {
                    std::cout << "NO EXPENSE ADDED\n";
                    break;
                }

                std::cout << "\n--- EXPENSE DETAILS ---\n";
                std::cout << "ID: " << expense.id << '\n';
                std::cout << "Date: " << expense.date << '\n';
                std::cout << "Amount: " << expense.amount << '\n';
                std::cout << "Category: " << expense.category << '\n';
                std::cout << "Description: " << expense.description << '\n';
                break;
            }

            case 3:
                std::cout << "Goodbye!\n";
                return 0;

            default:
                std::cout << "Invalid choice!\n";
        }
    }
}
