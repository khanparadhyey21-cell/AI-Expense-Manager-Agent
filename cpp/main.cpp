#include <algorithm>
#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
#include <vector>
#include <map>
using namespace std;
struct Expense { string description, category, date; double amount; };
int main(){
    vector<Expense> expenses; double budget=20000.0; int choice;
    cout << "=== AI EXPENSE MANAGER AGENT ===\nSet monthly budget (INR): ";
    if(!(cin>>budget)||budget<=0){cout<<"Invalid budget. Using INR 20000.\n";budget=20000;}
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    do{
        cout<<"\n1. Add expense\n2. View expenses and summary\n3. Get agent advice\n4. Exit\nChoose: ";
        if(!(cin>>choice)){cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');choice=0;}
        cin.ignore(numeric_limits<streamsize>::max(),'\n');
        if(choice==1){Expense e;cout<<"Description: ";getline(cin,e.description);cout<<"Category: ";getline(cin,e.category);cout<<"Date (DD-MM-YYYY): ";getline(cin,e.date);cout<<"Amount (INR): ";if(!(cin>>e.amount)||e.amount<=0){cout<<"Invalid amount.\n";cin.clear();cin.ignore(numeric_limits<streamsize>::max(),'\n');continue;}cin.ignore(numeric_limits<streamsize>::max(),'\n');expenses.push_back(e);cout<<"Expense added.\n";}
        else if(choice==2){double total=0;cout<<fixed<<setprecision(2);for(size_t i=0;i<expenses.size();++i){cout<<i+1<<". "<<expenses[i].description<<" | "<<expenses[i].category<<" | "<<expenses[i].date<<" | INR "<<expenses[i].amount<<"\n";total+=expenses[i].amount;}cout<<"Total: INR "<<total<<" / INR "<<budget<<"\nRemaining: INR "<<budget-total<<"\n";}
        else if(choice==3){double total=0;map<string,double> cats;for(const auto&e:expenses){total+=e.amount;cats[e.category]+=e.amount;}cout<<"Agent recommendation: ";if(total>budget)cout<<"You exceeded your budget by INR "<<fixed<<setprecision(2)<<total-budget<<". Reduce non-essential spending.\n";else if(total>=budget*.8)cout<<"You have used at least 80% of your budget. Be careful with upcoming expenses.\n";else cout<<"Your spending is within budget. Continue tracking expenses.\n";if(!cats.empty()){auto top=max_element(cats.begin(),cats.end(),[](const auto&a,const auto&b){return a.second<b.second;});cout<<"Highest category: "<<top->first<<" (INR "<<top->second<<").\n";}}
        else if(choice!=4)cout<<"Please choose 1-4.\n";
    }while(choice!=4);
    cout<<"Thank you for using AI Expense Manager Agent.\n";return 0;
}
