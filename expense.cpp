#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_set>
#include <cstddef>
#include <limits>
#include <fstream>

class Expense
{
private:
	int id;
	std::string date;
	double amount;
	std::string category;
	std::string description;
	
public:

int getId() const
{return id;}

std::string getDate() const
{return date;}

void setDate(std::string inputDate)
{date = inputDate;}

void setCategory(std::string inputCategory)
{category = inputCategory;}

std::string getCategory() const
{return category;}

void setDescription(std::string inputDescription)
{description = inputDescription;}

std::string getDescription() const
{return description;}

void setId(int set_id)
{id = set_id;}

 void setAmount(double value)
 {if(value>0){amount = value;}}
 
double getAmount() const
{return amount;}

Expense()
{amount =0;
id = 0;}

Expense(int inputId, double inputAmount)
{amount =0;
	setAmount(inputAmount);
setId(inputId);}
};

class ExpenseManager
{
private:
std::vector<Expense> expenses;

public:
void add_expense(const Expense& expense)
{
	expenses.push_back(expense);
}
void saveto_file()
{
	std::ofstream file("expense.txt",std::ios::out);
	if (!file.is_open())
	{std::cout<<"ERROR OPENING FILE";
	 return;
	 }
	 
	 file << "EXPENSE_TRACKER\n";
	 file << "ID  |  DATE  |  AMOUNT  | CATECORGY  | DESCRIPTION \n";
	for (const Expense& expense : expenses)
	{
		file<<expense.getId()<<"| "<<expense.getDate()<<"| "<<expense.getAmount()<<"| "<<expense.getCategory()<<"| "<<expense.getDescription()<<"\n";
	}
	file.close();
}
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
		std::cout<<"FILE CANNOT BE OPENED";
		return 1;
	}
	
	std::getline(file,header);
	std::getline(file,metadata);
	
	while(std::getline(file,line))
	{
		Expense expense;
		std::stringstream ss(line);
		std::string field;
		
		
		std::getline(ss,field,'|');
		int id;
		std::size_t pos;
		try
		{
		id = std::stoi(field,&pos);}//ids
		catch (const std::exception& e)
		{
			continue;
		}
		if (pos !=field.length())
		{
			continue;
		}
		expense.setId(id); 
		
		ss >> std::ws;
		std::getline(ss,field,'|'); //date;
		expense.setDate(field);
		
		ss >> std::ws;
		std::getline(ss,field,'|');//amount;
		double amount;
		try
		{
        amount = std::stod(field,&pos);
        }
        catch (const std::exception& e)
        {
        continue;
        }
        if (pos != field.length())
        {
			continue;
		}
        expense.setAmount(amount);
        
        ss >> std::ws;
		std::getline(ss,field,'|');//catecory;
		expense.setCategory(field);
		
		ss >> std::ws;
		std::getline(ss,field,'|');//description;
		expense.setDescription(field);
		 
		expenses.push_back(expense);
		if (id > max_id)
		{max_id = id;}
       
}
return max_id+1;
}
void display_expense() const
{
	if (expenses.empty())
	{
		std::cout<<"EMPTY LIST";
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
void searchIds(int id)
{
	if (expenses.empty())
	{
		std::cout<<"EMPTY LIST";
		return;
	}
	bool found = false;
	for (const Expense& ee : expenses)
	{if (id == ee.getId())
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
void deleteIds(int id)
{
	if (expenses.empty())
	{
		std::cout<<"EMPTY LIST";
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
					std::cout << "NEW DATE: ";
					std::getline(std::cin, date_new);

					// Collect and validate amount
					std::cout << "NEW AMOUNT: ";
					std::getline(std::cin, amount_input);

					std::stringstream amount_stream(amount_input);

					if (!(amount_stream >> amount_new) ||
					        (amount_stream >> std::ws, !amount_stream.eof()))
					{
						std::cout << "INVALID AMOUNT\n";
						return;
					}

					if (amount_new <= 0)
					{
						std::cout << "AMOUNT MUST BE GREATER THAN ZERO\n";
						return;
					}

					// Collect category
					std::cout << "NEW CATEGORY: ";
					std::getline(std::cin, category_new);

					// Collect description
					std::cout << "NEW DESCRIPTION: ";
					std::getline(std::cin, description_new);

					// Commit update only after successful input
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
int cin_check(std::string choicechecker)
{
    std::stringstream ss(choicechecker);
    int cin_value = 0;

    if (!(ss >> cin_value) || (ss >> std::ws, !ss.eof()))
    {
        return 0;
    }

    return cin_value;
}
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
		std::cout << "5. UPDATE BY ID\n";
		std::cout << "6. Exit\n";
		std::cout << "7. Expense Statistics\n";
		std::cout << "Choice: ";

		std::getline(std::cin,choicestream);
		choice = cin_check(choicestream);
		if (!choice) {
			continue;
		}


		switch (choice)
		{
		// ==================================
		// 1. ADD EXPENSE
		// ==================================

		case 1:
		{
			Expense expense{};
			expense.setId(next_id);

			std::cout << "Enter date: ";
			std::string date_input;
            std::cin >> date_input;
            expense.setDate(date_input);
			

			std::cout << "Enter amount: ";
            double amount_value=0;
			std::string amount_input;
			std::cin >> amount_input;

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

			std::string category_input;
			std::cout << "Enter Categoy: ";
            std::cin >> category_input;
            expense.setCategory(category_input);

			std::cout << "Enter description: ";
			std::string description_input;
            std::cin >> description_input;
            expense.setDescription(description_input);
            manager.add_expense(expense);
            manager.saveto_file();
			
			next_id++;
			std::cout << "Expense added successfully!\n";
			std::cin.ignore(
    std::numeric_limits<std::streamsize>::max(), '\n'
);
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

		// 3. SEARCH BY ID
        case 3:
        {
			std::string id;
            int id_topass;

    std::cout << "Enter ID of the expense: ";
    std::cin >> id;

    id_topass = cin_check(id);

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (id_topass <= 0)
    {
        std::cout << "INVALID ID\n";
        break;
    }

    manager.searchIds(id_topass);
    break;
}

// 4. DELETE BY ID
case 4:
{
    std::string id;
    int id_topass;

    std::cout << "Enter ID to delete: ";
    std::cin >> id;

    id_topass = cin_check(id);

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (id_topass <= 0)
    {
        std::cout << "INVALID ID\n";
        break;
    }

    manager.deleteIds(id_topass);
    manager.saveto_file();
    break;
}

// 5. UPDATE BY ID
case 5:
{
    std::string id;
    int id_topass;

    std::cout << "ENTER THE ID: ";
    std::cin >> id;

    id_topass = cin_check(id);

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (id_topass <= 0)
    {
        std::cout << "INVALID ID\n";
        break;
    }

    manager.updateIds(id_topass);
    manager.saveto_file();
    break;
}
case 6:{std::cout<<"EXITING\n";
	    state = false;
	    break;}
		case 7:
		{
			manager.expenses_stat();
			break;
		}
	}
}
	return 0;
}

