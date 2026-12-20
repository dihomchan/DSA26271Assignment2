#include "User.h"
#include "Inventory.h"
#include <iostream>

using namespace std;

User::User() {
    userID = "";
    username = "";
    role = "";
}

User::User(string id, string name, string r) {
    userID = id;
    username = name;
    role = r;
}

User::~User() {}

string User::getUserID() const { return userID; }
string User::getUsername() const { return username; }
string User::getRole() const { return role; }
void User::setUsername(string name) { username = name; }

void User::searchMenu(Inventory& sys) {
    int choice;
    cout << "\n--- Search Inventory ---\n"
         << "1. Search by Item ID\n"
         << "2. Search by Item Name\n"
         << "3. Search by Category\n"
         << "Enter choice: ";
    cin >> choice;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[Error] Invalid option. Please enter a number.\n";
        return;
    }

    string query;
    if (choice == 1) {
        cout << "Enter exact Item ID (e.g., I005): ";
        cin >> query;
        Inventory *found = sys.searchByID(query);
        if (found != NULL) {
            cout << endl;
            sys.printTableHeader();
            found->displayItem();
        } 
        else 
        {
            cout << "[Result] No item found with ID '" << query << "'.\n";
        }
    } 
    else if (choice == 2) 
    {
        cout << "Enter Item Name keyword: ";
        getline(cin >> ws, query);
        sys.linearSearch(query, false);
    } 
    else if (choice == 3) 
    {
        cout << "Enter Category keyword: ";
        getline(cin >> ws, query);
        sys.linearSearch(query, true);
    } 
    else 
    {
        cout << "[Error] Invalid search option.\n";
    }
}