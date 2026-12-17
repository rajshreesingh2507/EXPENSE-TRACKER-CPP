#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <cstdio>
using namespace std;

struct Expense {
    int id;
    string date;
    string category;
    string description;
    double amount;
};

vector<Expense> expenses;
int nextId = 1;

void loadExpenses() {
    ifstream file("expenses.txt");
    Expense e;

    while (file >> e.id) {
        file.ignore();
        getline(file, e.date);
        getline(file, e.category);
        getline(file, e.description);
        file >> e.amount;
        file.ignore();

        expenses.push_back(e);
        if (e.id >= nextId)
            nextId = e.id + 1;
    }
    file.close();
}

void saveExpenses() {
    ofstream file("expenses.txt");

    for (const auto &e : expenses) {
        file << e.id << '\n'
             << e.date << '\n'
             << e.category << '\n'
             << e.description << '\n'
             << e.amount << '\n';
    }

    file.close();
}

void addExpense() {
    Expense e;
    e.id = nextId++;

    cout << "\nEnter Date (DD-MM-YYYY): ";
    getline(cin, e.date);

    cout << "Enter Category: ";
    getline(cin, e.category);

    cout << "Enter Description: ";
    getline(cin, e.description);

    cout << "Enter Amount: ";
    cin >> e.amount;
    cin.ignore();

    if (e.amount <= 0) {
        cout << "Invalid amount!\n";
        nextId--;
        return;
    }

    expenses.push_back(e);
    saveExpenses();

    cout << "\nExpense added successfully!\n";
}

void viewExpenses() {
    if (expenses.empty()) {
        cout << "\nNo expenses found!\n";
        return;
    }

    cout << "\n========== ALL EXPENSES ==========\n";

    for (const auto &e : expenses) {
        cout << "\nID: " << e.id;
        cout << "\nDate: " << e.date;
        cout << "\nCategory: " << e.category;
        cout << "\nDescription: " << e.description;
        cout << "\nAmount: Rs. " << fixed
             << setprecision(2) << e.amount;
        cout << "\n----------------------------------\n";
    }
}

void searchExpense() {
    int id;
    cout << "\nEnter Expense ID: ";
    cin >> id;
    cin.ignore();

    for (const auto &e : expenses) {
        if (e.id == id) {
            cout << "\nExpense Found!\n";
            cout << "Date: " << e.date << endl;
            cout << "Category: " << e.category << endl;
            cout << "Description: " << e.description << endl;
            cout << "Amount: Rs. " << e.amount << endl;
            return;
        }
    }

    cout << "\nExpense not found!\n";
}

void totalExpenses() {
    double total = 0;

    for (const auto &e : expenses) {
        total += e.amount;
    }

    cout << "\nTotal Expenses: Rs. "
         << fixed << setprecision(2) << total << endl;
}

void deleteExpense() {
    int id;
    cout << "\nEnter Expense ID to delete: ";
    cin >> id;
    cin.ignore();

    for (auto it = expenses.begin(); it != expenses.end(); ++it) {
        if (it->id == id) {
            expenses.erase(it);
            saveExpenses();
            cout << "\nExpense deleted successfully!\n";
            return;
        }
    }

    cout << "\nExpense not found!\n";
}

int main() {
    loadExpenses();

    int choice;

    do {
        cout << "\n========== EXPENSE TRACKER ==========\n";
        cout << "1. Add Expense\n";
        cout << "2. View All Expenses\n";
        cout << "3. Search Expense\n";
        cout << "4. Calculate Total Expenses\n";
        cout << "5. Delete Expense\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }
        cin.ignore();

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: searchExpense(); break;
            case 4: totalExpenses(); break;
            case 5: deleteExpense(); break;
            case 6: cout << "\nThank you for using Expense Tracker!\n"; break;
            default: cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}