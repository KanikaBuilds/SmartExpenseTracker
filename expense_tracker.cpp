#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct Expense {
    string category;
    float amount;
};

void addExpense() {
    Expense e;
    ofstream file("expenses.txt", ios::app);

    cout << "\nEnter expense category (Food/Travel/Shopping/etc.): ";
    cin.ignore();
    getline(cin, e.category);

    cout << "Enter amount spent: Rs.";
    cin >> e.amount;

    file << e.category << " " << e.amount << endl;
    file.close();

    cout << "\nExpense added successfully!\n";
}

void viewExpenses() {
    ifstream file("expenses.txt");
    if (!file) {
        cout << "\nNo expenses recorded yet!\n";
        return;
    }

    cout << "\n---------------------------------------------\n";
    cout << setw(25) << left << "Category" << setw(15) << "Amount (₹)\n";
    cout << "---------------------------------------------\n";

    Expense e;
    float total = 0;
    while (file >> e.category >> e.amount) {
        cout << setw(25) << left << e.category << setw(15) << e.amount << endl;
        total += e.amount;
    }
    cout << "---------------------------------------------\n";
    cout << setw(25) << left << "TOTAL" << setw(15) << total << endl;
    cout << "---------------------------------------------\n";

    file.close();
}

void analyzeExpenses() {
    ifstream file("expenses.txt");
    if (!file) {
        cout << "\nNo expenses to analyze!\n";
        return;
    }

    float food = 0, travel = 0, shopping = 0, others = 0;
    Expense e;

    while (file >> e.category >> e.amount) {
        if (e.category == "Food" || e.category == "food")
            food += e.amount;
        else if (e.category == "Travel" || e.category == "travel")
            travel += e.amount;
        else if (e.category == "Shopping" || e.category == "shopping")
            shopping += e.amount;
        else
            others += e.amount;
    }

    float total = food + travel + shopping + others;
    if (total == 0) {
        cout << "\nNo expenses to analyze!\n";
        return;
    }

    cout << "\nExpense Analysis Report:\n";
    cout << "---------------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Food: " << (food / total) * 100 << "%\n";
    cout << "Travel: " << (travel / total) * 100 << "%\n";
    cout << "Shopping: " << (shopping / total) * 100 << "%\n";
    cout << "Others: " << (others / total) * 100 << "%\n";
    cout << "---------------------------------------------\n";

    if (food > travel && food > shopping && food > others)
        cout << "You spent the most on Food!\n";
    else if (travel > food && travel > shopping && travel > others)
        cout << "You spent the most on Travel!\n";
    else if (shopping > food && shopping > travel && shopping > others)
        cout << "You spent the most on Shopping!\n";
    else
        cout << "You spent the most on Other categories!\n";

    file.close();
}

int main() {
    int choice;
    do {
        cout << "\n=============================================\n";
        cout << "          SMART EXPENSE TRACKER \n";
        cout << "=============================================\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Analyze Expenses\n";
        cout << "4. Exit\n";
        cout << "---------------------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: analyzeExpenses(); break;
            case 4: cout << "\nThank you for using Smart Expense Tracker!\n"; break;
            default: cout << "\nInvalid choice. Try again!\n";
        }

    } while (choice != 4);

    return 0;
}
