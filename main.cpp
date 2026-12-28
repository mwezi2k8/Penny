#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

/* PENNY - THE EXPENSE TRACKER
Choice 1- Add expense
Choice 2- View expense
Choice 3- Category-wise summary
Choice 4- Set a budget
Choice 5- Save & exit  */

struct Expense{
    double amount;
    string category;
    string description;
    string date;
};

struct Budget{
    string category;
    double limit;
};

int main() {

    int choice=0;
    Expense e1;
    Budget b1;

    vector<Expense> expense;
    vector<Budget> budget;

    ifstream expenseFile("expense.txt");
    while(expenseFile >> e1.amount){
        expenseFile.ignore();
        getline(expenseFile, e1.category);
        getline(expenseFile, e1.description);
        getline(expenseFile, e1.date);
        expense.push_back(e1);
    }
    expenseFile.close();

    ifstream budgetFile("budget.txt");
    while(getline(budgetFile, b1.category)){
        budgetFile>>b1.limit;
        budgetFile.ignore();
        budget.push_back(b1);
    }
    budgetFile.close();
    
    do{
        cout<<"PENNY - THE EXPENSE TRACKER"<<endl<<"Choice 1- Add expense"<<endl<<"Choice 2- View expense"<<endl<<"Choice 3- Category-wise summary"<<endl<<"Choice 4- Set a budget"<<endl<<"Choice 5- Save & exit"<<endl<<"Select your choice: ";
        cin>>choice;
        switch(choice){

            case 1:
            {
            cout<<"Add expense selected "<<endl;
            cout<<"Enter expense: ";
            cin>>e1.amount;
            cout<<"Enter category: ";
            cin.ignore();
            getline(cin, e1.category);
            cout<<"Enter description: ";
            getline(cin, e1.description);
            cout<<"Enter date: ";
            getline(cin, e1.date);
            expense.push_back(e1);
            cout<<"Success ";
            break;
            }

            case 2:
            {
                cout<<"View expense selected "<<endl;
                if(expense.empty()){
                    cout<<"No expenses recorded yet";
                }
                else{
                    for(int i=0; i<expense.size(); i++){
                        cout<<"Expense no. : "<<i+1<<endl;
                        cout<<"Expense: "<<expense[i].amount<<endl;
                        cout<<"Category: "<<expense[i].category<<endl;
                        cout<<"Description: "<<expense[i].description<<endl;
                        cout<<"Date: "<<expense[i].date<<endl;
                    }
                }
                break;
            }

            case 3:
            {
              cout<<"Category-wise summary selected "<<endl;
              if(expense.empty()){
                    cout<<"No expenses recorded yet";
               }
               else{
                string categorycheck;
                cout<<"Enter category for summary: ";
                cin.ignore();
                getline(cin, categorycheck);
                double total=0;
                for(int i=0; i<expense.size(); i++){
                    if(expense[i].category == categorycheck){
                        total+=expense[i].amount;
                    }
                }
                if(total!=0)
                cout<<"The total amount spent on "<<categorycheck<<" is equal to "<<total<<endl;
                else
                cout<<"No expense found under this category";
                bool check=false;
                for(int i=0; i<budget.size(); i++){
                    if(budget[i].category==categorycheck){
                        if(total==budget[i].limit){
                            cout<<"Budget has been completely used"<<endl;
                        }
                        else if(total > budget[i].limit){
                            cout<<"Budget exceeded by "<<total-budget[i].limit<<endl;
                        }
                        else{
                            cout<<"Budget remaining "<<budget[i].limit-total<<endl;
                        }
                        check=true;
                    }
                }
                if(check==false){
                     cout<<"No budget set for this category"<<endl;
                }
               }
              break;
            }
            case 4:
            {
                cout<<"Set a budget selected "<<endl;
                cout<<"Select category ";
                cin.ignore();
                getline(cin, b1.category);
                bool found= false;
                cout<<"Enter the budget amount ";
                cin>>b1.limit;
                for(int i=0; i<budget.size(); i++){
                    if(budget[i].category == b1.category){
                        budget[i].limit=b1.limit;
                        found=true;
                    }
                }
                if(found==false)
                budget.push_back(b1);
                break;
            }

            case 5:{
                ofstream expenseFile("expense.txt");
                for(int i=0; i<expense.size(); i++){
                    expenseFile<<expense[i].amount<<endl;
                    expenseFile<<expense[i].category<<endl;
                    expenseFile<<expense[i].description<<endl;
                    expenseFile<<expense[i].date<<endl;
                }
                expenseFile.close();
                ofstream budgetFile("budget.txt");
                for(int i=0; i<budget.size(); i++){
                    budgetFile<<budget[i].category<<endl;
                    budgetFile<<budget[i].limit<<endl;
                }
                budgetFile.close();
                cout<<"Exiting penny "<<endl;
                break;
            }

            default:
            cout<<"Invalid choice ";
        }
        cout<<endl;
    }
    while(choice!=5);
    
}

