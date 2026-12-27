
#include <iostream>
#include <string>
#include <sstream>

struct Expense {
    int id;
    std::string date;
    double amount;
    std::string item;
};

int main() {
    std::string input;
    Expense expense{};
    int choice = 0;

    while (true) {
        std::cout << "\n--- EXPENSE TRACKER ---\n";
        std::cout << "1. Add Expense\n";
        std::cout << "2. Display Expense\n";
        std::cout << "3. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {

            case 1: {
                expense.id++;

                std::cout << "Enter date, amount, item (comma separated): ";
                std::getline(std::cin, input);

                std::stringstream ss(input);

                std::getline(ss, expense.date, ',');
                ss >> expense.amount;

                if (ss.fail()) {
                    std::cout << "INVALID AMOUNT\n";
                    break;
                }

                ss.ignore();
                std::getline(ss, expense.item);

                if (expense.date.empty() || expense.item.empty()) {
                    std::cout << "INCOMPLETE INPUT\n";
                    break;
                }

                std::cout << "Expense added successfully!\n";
                break;
            }

            case 2: {
                std::cout << "\n--- EXPENSE DETAILS ---\n";
                std::cout << "ID: " << expense.id << '\n';
                std::cout << "Date: " << expense.date << '\n';
                std::cout << "Amount: " << expense.amount << '\n';
                std::cout << "Item: " << expense.item << '\n';
                break;
            }

            case 3: {
                std::cout << "Goodbye!\n";
                return 0;
            }

            default: {
                std::cout << "Invalid choice!\n";
                break;
            }
        }
    }

    return 0;
}
