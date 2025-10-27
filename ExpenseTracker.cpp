/*#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct Expense {
    string category;
    double amount;
};

class Expense_tracker {
    public:
    
    int choice;
    int balance;
    vector<Expense> expenses;
    
    void saveToFile() {
	    ofstream file("data.txt");
	    if (!file) {
		cout << "Could not save data." << endl;
		return;
	    }

	    file << "balance " << balance << endl;

	    for (const auto& expense : expenses) {
		file << expense.category << " " << expense.amount << endl;
	    }

	    file.close();
	    cout << "Data saved!\n";
    }
    
    void loadFromFile() {
	    ifstream file("data.txt");
	    if (!file) {
		cout << "No saved data found. Starting fresh.\n";
		return;
	    }

	    string category;
	    double amount;

	    expenses.clear();

	    string word;
	    file >> word >> balance;

	    while (file >> category >> amount) {
		expenses.push_back({category, amount});
	    }

	    file.close();
	    cout << "Data loaded from file!\n";
    }
    
    Expense_tracker() {
	    ifstream file("data.txt");

	    if (!file) {
		cout << "No saved data found. Starting fresh.\n";
		cout << "Enter your balance: ";
		cin >> balance;
		saveToFile();
	    } else {
		loadFromFile();
	    }
    }

    
    void viewBalance(double balance) {
        double total_spent=0;
        for(const auto& expense : expenses) {
            total_spent += expense.amount;
        }
    	double new_balance = balance - total_spent;
    	cout<< new_balance<<endl;
    }
    
    void loadExpense() {
        for (int i = 0; i < expenses.size(); i++) {
            cout << i+1 << ". Category : " << expenses[i].category << "| amount : "<< expenses[i].amount <<endl;
        }
    }
    
    void get_info_bout_the_menu() {
        bool breaking_the_menu = false;
        while(!breaking_the_menu) {
            cout<<"\nEnter any of the following options ;-"<<endl;
            cout<<"1. Add Expense. "<<endl;
            cout<<"2. View Expense. "<<endl;
            cout<<"0. Exit."<<endl<<endl;
        
            cin>>choice;
            
            if(choice == 1) {
                add_expense();
		viewBalance(balance);
            } else if(choice == 2) {
		loadExpense();
		viewBalance(balance);
            }else if(choice == 0) {
                breaking_the_menu = true;
            }
        }
    }
    
    void add_expense() {
        string category;
        double amount;
        cout<<"Enter the category:- "<<endl;
        cin.ignore();
        getline(cin, category);
        
        cout<<"Enter the amount :-"<<endl;
        cin>>amount;
        
        expenses.push_back({category, amount});
        saveToFile();
        cout<<"Saved to file"<<endl;
    }
    
};*/

/*#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

struct Expense {
    string category;
    double amount;
};

class ExpenseTracker {
public:
    vector<Expense> expenses;
    double balance = 0;

    ExpenseTracker() {
        loadBalance();
        loadExpenses();
    }

    void loadBalance() {
        ifstream file("balance.txt");
        if (file) file >> balance;
        else {
            cout << "Enter your starting balance: ";
            cin >> balance;
            saveBalance();
        }
        file.close();
    }

    void saveBalance() {
        ofstream file("balance.txt");
        file << balance;
        file.close();
    }

    void loadExpenses() {
        ifstream file("expenses.txt");
        expenses.clear();
        string line;
        while (getline(file, line)) {
            size_t sep = line.find("||");
            if (sep != string::npos) {
                string category = line.substr(0, sep);
                double amount = stod(line.substr(sep + 2));
                expenses.push_back({category, amount});
            }
        }
        file.close();
    }

    void addExpense() {
        string category;
        double amount;
        cin.ignore();
        cout << "Enter category: ";
        getline(cin, category);
        cout << "Enter amount: ";
        cin >> amount;

        expenses.push_back({category, amount});
        balance -= amount;
        saveBalance();

        ofstream file("expenses.txt", ios::app);
        file << category << "||" << amount << endl;
        file.close();
    }

    void viewExpenses() {
        for (int i = 0; i < expenses.size(); ++i) {
            cout << i + 1 << ". " << expenses[i].category << " - " << expenses[i].amount << endl;
        }
    }

    void viewBalance() {
        cout << "\nRemaining Balance: " << balance << endl;
    }

    void menu() {
        while (true) {
            cout << "\n1. Add Expense\n2. View Expenses\n3. View Balance\n0. Exit\n";
            int choice;
            cin >> choice;

            if (choice == 1) addExpense();
            else if (choice == 2) viewExpenses();
            else if (choice == 3) viewBalance();
            else if (choice == 0) break;
        }
    }
};

int main() {
    ExpenseTracker tracker;
    tracker.menu();
    return 0;
}*/


#include <iostream>
#include <vector>
#include <string>
#include <mongocxx/client.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>
#include <bsoncxx/json.hpp>
#include <bsoncxx/builder/stream/document.hpp>

using namespace std;
using bsoncxx::builder::stream::document;
using bsoncxx::builder::stream::finalize;

struct Expense {
    string name;
    int amount;
    string catagory;
};

class ExpenseTracker {
private:
    vector<Expense> expenses;
    mongocxx::client client;
    mongocxx::database db;
    mongocxx::collection collection;

public:
    int main_menuChoice;

    ExpenseTracker() : client(mongocxx::uri("mongodb://localhost:27017")) {
        db = client["expense_tracker_db"];
        collection = db["expenses"];
    }

    void add_expense() {
        Expense exp;
        cout << "Category : ";
        cin >> exp.catagory;
        cout << "Name     : ";
        cin >> exp.name;
        cout << "Amount   : ";
        cin >> exp.amount;

        expenses.push_back(exp);

        bsoncxx::document::value doc = document{}
            << "catagory" << exp.catagory
            << "name" << exp.name
            << "amount" << exp.amount
            << finalize;
        collection.insert_one(doc.view());

        cout << "Expense saved! Press q to return to menu: ";
        char val;
        cin >> val;

        if (val == 'q') main_menu();
    }

    void view_expenses() {
        cout << "\n=== Expenses from MongoDB ===\n";
        auto cursor = collection.find({});
        for (auto&& doc : cursor) {
            cout << bsoncxx::to_json(doc) << endl;
        }
    }

    void main_menu() {
        cout << "\n1. Add Expense\n";
        cout << "2. View your expenses\n";
        cout << "Choice: ";
        cin >> main_menuChoice;

        switch (main_menuChoice) {
            case 1:
                add_expense();
                break;
            case 2:
                view_expenses();
                break;
            default:
                cout << "Invalid option.\n";
                break;
        }
    }
};

int main() {
    mongocxx::instance inst{};
    ExpenseTracker et;
    et.main_menu();
    return 0;
}

