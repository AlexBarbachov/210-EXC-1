#include <iostream>
using std::cout;
using std::cin;
using std::endl;

#include <string>
using std::string;
using std::getline;

#include <iomanip>
using std::setw;

#include <algorithm>
using std::transform;
using std::tolower;

/**************************************
 * Struct: Expense
 * Description:
 *     Holds the amount and attributes of an expense
 ****************************************/
struct Expense {
    double amount;
    string description;
};

/**************************************
 * Function: showAllExpenses
 * Parameters
 *     expenses (IN): array of Expense structs
 *     count (IN): number of expenses entered by user
 * Return:
 *     void
 * Description:
 *     Displays all the entered expenses in a formatted way.
 ****************************************/
void showAllExpenses(const Expense expenses[], int count) {
    if (count == 0) {
        cout << "There are no expense entries available.\n";
    } else {
        cout << "Expenses:\n";
        for (int i = 0; i < count; i++) {
            cout << "AMOUNT(" << expenses[i].amount << ") DESC(" << expenses[i].description << ")\n";
        }
    }
}

/**************************************
 * Function: addExpense
 * Parameters
 *     expenses (IN/OUT): array of Expense structs
 *     count (IN/OUT): reference to the number of expenses
 * Return:
 *     void
 * Description:
 *     Adds a new expense entry after validating user input.
 ****************************************/
void addExpense(Expense expenses[], int &count) {
    if (count >= 100) {
        cout << "You have reached the maximum number of expense entries.\n";
        return;
    }

    string description;
    double amount;

    // Input the description
    cout << "Please enter the description for the expense: ";
    getline(cin >> std::ws, description);  // Using ws to ignore leading whitespaces

    while (description.empty()) {
        cout << "Invalid input. Description cannot be empty. Try again: ";
        getline(cin >> std::ws, description);
    }

    // Input the amount
    cout << "Please enter the amount: ";
    cin >> amount;
    while (amount <= 0) {
        cout << "Invalid amount. Amount cannot be zero or negative. Try again: ";
        cin >> amount;
    }

    // Add the new expense
    expenses[count].description = description;
    expenses[count].amount = amount;
    count++;
}

/**************************************
 * Function: toLowerCase
 * Parameters
 *     str (IN/OUT): the string to convert to lowercase
 * Return:
 *     void
 * Description:
 *     Converts the input string to lowercase for case-insensitive comparison.
 ****************************************/
void toLowerCase(string &str) {
    transform(str.begin(), str.end(), str.begin(), [](unsigned char c) { return tolower(c); });
}

/**************************************
 * Function: searchExpensesByString
 * Parameters
 *     expenses (IN): array of Expense structs
 *     count (IN): number of expenses
 *     searchStr (IN): substring to search for in descriptions
 * Return:
 *     void
 * Description:
 *     Searches and displays expenses that contain the search string (case-insensitive).
 ****************************************/
void searchExpensesByString(const Expense expenses[], int count, const string &searchStr) {
    string searchLower = searchStr;
    toLowerCase(searchLower);  // Convert search string to lowercase once

    bool found = false;
    for (int i = 0; i < count; i++) {
        string descLower = expenses[i].description;
        toLowerCase(descLower);  // Convert description to lowercase for comparison
        if (descLower.find(searchLower) != string::npos) {
            cout << "AMOUNT(" << expenses[i].amount << ") DESC(" << expenses[i].description << ")\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No expenses found containing the string \"" << searchStr << "\".\n";
    }
}

/**************************************
 * Function: searchExpensesByAmount
 * Parameters
 *     expenses (IN): array of Expense structs
 *     count (IN): number of expenses
 *     amount (IN): minimum amount to search for
 * Return:
 *     void
 * Description:
 *     Searches and displays expenses with an amount greater than or equal to the input.
 ****************************************/
void searchExpensesByAmount(const Expense expenses[], int count, double amount) {
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (expenses[i].amount >= amount) {
            cout << "AMOUNT(" << expenses[i].amount << ") DESC(" << expenses[i].description << ")\n";
            found = true;
        }
    }

    if (!found) {
        cout << "No expenses found greater than or equal to " << amount << ".\n";
    }
}

int main() {
    const int MAX_EXPENSES = 100;
    Expense expenses[MAX_EXPENSES];
    int count = 0; // Number of expenses entered

    int option;

    cout << "Welcome to my expense tracker.\n";


    // output
    do {
        cout << "\nExpense Tracking Menu:\n";
        cout << "  1. Show all\n";
        cout << "  2. Spend\n";
        cout << "  3. Search expenses containing this string\n";
        cout << "  4. Search expenses with greater than or equal to this amount\n";
        cout << "  5. Exit\n";
        cout << "Enter your option: ";
        cin >> option;

        switch (option) {
            case 1:
                showAllExpenses(expenses, count);
                break;
            case 2:
                addExpense(expenses, count);
                break;
            case 3: {
                string searchStr;
                cout << "Please enter the search string: ";
                cin >> searchStr;
                searchExpensesByString(expenses, count, searchStr);
                break;
            }
            case 4: {
                double amount;
                cout << "Please enter the amount: ";
                cin >> amount;
                searchExpensesByAmount(expenses, count, amount);
                break;
            }
            case 5:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Please try again.\n";
        }
    } while (option != 5);

    return 0;
}
