#include <iostream>
#include <string>
#include <sstream>
#include <vector>

struct Expense {
    int id;
    std::string date;
    double amount;
    std::string category;
    std::string description;
};

int main() {
     
    std::vector<Expense> expenses;
    
    int choice = 0;
    int next_id = 1;
    while (true) {
        std::cout << "\n--- EXPENSE TRACKER ---\n";
        std::cout << "1. Add Expense\n";
        std::cout << "2. Display Expense\n";
        std::cout << "3. SEARCH BY ID\n";
        std::cout << "4. DELETE BY ID\n";
        std::cout << "5. EXIT\n";
        std::cout << "6. EXPENSE STATISTICS\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        switch (choice) {
            case 1: {
				Expense expense{};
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
                expenses.push_back(expense);
                next_id++;
                std::cout << "Expense added successfully!\n";
                break;
            }

           case 2: {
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
                   std::cout << "\n-------------------\n";
               }
               break;
             }
            case 3:
            {
				 if (expenses.empty()) 
			   {
				   std::cout << "No expenses found!\n";
                   break;
               }
                int id;
                std::cout<<"enter ID of the expense ";
                std::cin>>id;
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
                        std::cout << "\n-------------------\n";
                        found = true;
                        break;
                    }
				}
				if (!found)
				{
					std::cout<<"NOT FOUND";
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
                std::cout<<"ENTER THE ID to delete ";
                std::cin>>id;
                bool found = false;
                for (std::size_t i=0;i<expenses.size();i++)
                {
					if (id == expenses[i].id)
					{
						expenses.erase(expenses.begin() + i);
                        std::cout<<"DELETED";
                        found = true;
                        break;
					}
				}
				if (!found)
				{
					std::cout<<"The id is not in the array";
				}
				break;
			}
            case 5:
                std::cout << "Goodbye!\n";
                return 0;
            
            case 6:
            {
				if (expenses.empty())
				{
					std::cout<<"EMPTY CHART;";
					break;
				}
				int choice_submenu;
				
				double avg=0;
				double highest=expenses[0].amount;
				double lowest=expenses[0].amount;
				int cc=0;
				int tsc=0;
				while (true)
				{
					std::cout << "1.Total Expenses\n";
                    std::cout << "2. Average Expense\n";
                    std::cout << "3. Highest Expense\n";
                    std::cout << "4. Lowest Expense\n";
                    std::cout << "5. Category Count\n"; 
                    std::cout << "6. Total Spending by Category\n"; 
                    std::cout << "7. Back to Main Menu\n";
                    std::cout << "ENTER CHOICE ";
                    std::cin >> choice_submenu;
                    double total=0;
                    for(size_t i=0;i<expenses.size();i++)
						      {
								  
								  total+=expenses[i].amount;
							  }
					avg = total/expenses.size();
					
					for(size_t i=1;i<expenses.size();i++)
					{
						if (lowest>expenses[i].amount)
						{
							lowest = expenses[i].amount;
						}
						if (highest < expenses[i].amount)
						{
							highest = expenses[i].amount;
						}
					
					}
							  
                    switch(choice_submenu)
                    {
						case 1:
						      std::cout<<"total "<<total;
						      break;
						      
					    case 2:
					         std::cout<<"average "<<avg;
						     break;
						
						case 3:
						     std::cout << "highest" << highest;
						     break;
						
						case 4: std:cout << "Lowest" << lowest;
						        break;
					}
                    
                  
				}
			}

            default:
                std::cout << "Invalid choice!\n";
        }
    }
}
