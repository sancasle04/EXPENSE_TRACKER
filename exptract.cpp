#include <iostream>
#include <string>
#include <sstream>
struct Expense{
   std::string date;
   double amount;
   std::string item;};
int main()
{

  std::string input;
  Expense expense;

  std::cout<<"DATE AMOUNT ITEM SEPERATED BY COMMA";

  std::getline(std::cin,input);
  std::stringstream ss(input);
  std::getline(ss,expense.date,',');
  ss>>expense.amount;
  ss.ignore(); //ignoring the comma
  std::getline(ss,expense.item);
  
  std::cout<<expense.date<<"\n"<<expense.amount<<"\n"<<expense.item;

}
