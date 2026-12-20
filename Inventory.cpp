#include "Inventory.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cctype>

using namespace std;

Inventory::Inventory()
{
    itemID = "";
    itemName = "";
    category = "";
    quantity = 0;
    unitPrice = 0.0;
    reorderLevel = 0;
    itemCount = 0;
    fileName = "";
    isModified = false;
    head = NULL;
    tail = NULL;
    next = NULL;
    prev = NULL;
}

Inventory::Inventory(string file)
{
    itemID = "";
    itemName = "";
    category = "";
    quantity = 0;
    unitPrice = 0.0;
    reorderLevel = 0;
    itemCount = 0;
    fileName = file;
    isModified = false;
    head = NULL;
    tail = NULL;
    next = NULL;
    prev = NULL;
}

Inventory::Inventory(string id, string name, string cat, int qty, double price, int reorder)
{
    itemID = id;
    itemName = name;
    category = cat;
    quantity = qty;
    unitPrice = price;
    reorderLevel = reorder;
    itemCount = 0;
    fileName = "";
    isModified = false;
    head = NULL;
    tail = NULL;
    next = NULL;
    prev = NULL;
}

Inventory::~Inventory()
{
    Inventory *currNode = head;
    while (currNode != NULL)
    {
        Inventory *tempNode = currNode;
        currNode = currNode->next;
        delete tempNode;
    }
}

string Inventory::getItemID() const { return itemID; }
string Inventory::getItemName() const { return itemName; }
string Inventory::getCategory() const { return category; }
int Inventory::getQuantity() const { return quantity; }
double Inventory::getUnitPrice() const { return unitPrice; }
int Inventory::getReorderLevel() const { return reorderLevel; }
string Inventory::getFileName() const { return fileName; }
bool Inventory::getIsModified() const { return isModified; }
int Inventory::getItemCount() const { return itemCount; }

void Inventory::setItemName(string name) { this->itemName = name; }
void Inventory::setCategory(string cat) { category = cat; }
void Inventory::setQuantity(int qty) { quantity = qty; }
void Inventory::setUnitPrice(double price) { unitPrice = price; }
void Inventory::setReorderLevel(int level) { reorderLevel = level; }

bool Inventory::isLowStock() const
{
    return quantity <= reorderLevel;
}

void Inventory::displayItem() const
{
    cout << setw(8) << left << itemID << " "
         << setw(30) << left << itemName << " "
         << setw(10) << left << category << " "
         << setw(5) << left << quantity << " "
         << setw(12) << left << fixed << setprecision(2) << unitPrice << " "
         << setw(15) << left << reorderLevel << " "
         << setw(11) << left << (isLowStock() ? "Low" : "OK") << endl;
}

string Inventory::toLower(string s) const
{
    for (size_t i = 0; i < s.length(); i++)
    {
        s[i] = static_cast<char>(tolower(static_cast<unsigned char>(s[i])));
    }
    return s;
}

void Inventory::printTableHeader() const
{
    cout << "ItemID |          Item Name           | Category | Qty | Unit Price | Reorder Level | Low Stock " << endl;
}

bool Inventory::loadFromFile()
{
    ifstream inFile(fileName);
    if (!inFile)
    {
        cout << "[Notice] Could not open file: " << fileName << " (Starting fresh).\n";
        isModified = false;
        return false;
    }

    string line;
    itemCount = 0;

    while (getline(inFile, line))
    {
        if (line.empty())
            continue;

        // Extract Item ID (first token)
        size_t firstSpace = line.find_first_of(" \t");
        if (firstSpace == string::npos)
            continue;
        string id = line.substr(0, firstSpace);
        string rest = line.substr(firstSpace + 1);

        // Extract Reorder Level (last token)
        size_t pos4 = rest.find_last_of(" \t");
        if (pos4 == string::npos)
            continue;
        int reorder = stoi(rest.substr(pos4 + 1));
        rest = rest.substr(0, pos4);

        // Extract Unit Price (second from last)
        size_t pos3 = rest.find_last_of(" \t");
        if (pos3 == string::npos)
            continue;
        double price = stod(rest.substr(pos3 + 1));
        rest = rest.substr(0, pos3);

        size_t pos2 = rest.find_last_of(" \t");
        if (pos2 == string::npos)
            continue;
        int qty = stoi(rest.substr(pos2 + 1));
        rest = rest.substr(0, pos2);

        size_t pos1 = rest.find_last_of(" \t");
        if (pos1 == string::npos)
            continue;
        string cat = rest.substr(pos1 + 1);
        string name = rest.substr(0, pos1);

        // Create new node and attach at the end
        Inventory *newNode = new Inventory(id, name, cat, qty, price, reorder);
        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        itemCount++;
    }

    inFile.close();
    isModified = false;
    return true;
}

bool Inventory::saveToFile()
{
    if (!isModified)
    {
        return false;
    }

    ofstream outFile(fileName);
    if (!outFile)
    {
        cout << "[Error] Error opening the file for writing: " << fileName << endl;
        return false;
    }

    Inventory *currNode = head;
    while (currNode != NULL)
    {
        outFile << currNode->getItemID() << " "
                << currNode->getItemName() << " "
                << currNode->getCategory() << " "
                << currNode->getQuantity() << " "
                << fixed << setprecision(2) << currNode->getUnitPrice() << " "
                << currNode->getReorderLevel() << "\n";
        currNode = currNode->next;
    }

    outFile.close();
    isModified = false;
    return true;
}

// Add Node
bool Inventory::addInventory_Front(Inventory *newNode)
{
    if (searchByID(newNode->getItemID()) != NULL)
    {
        // printTableHeader();
        cout << "[Error] Item ID '" << newNode->getItemID() << "' already exists!\n";
        return false;
    }

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }

    else
    {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    itemCount++;
    isModified = true;
    saveToFile();
    return true;
}

bool Inventory::addInventory_End(Inventory *newNode)
{
    if (searchByID(newNode->getItemID()) != NULL)
    {
        // printTableHeader();
        cout << "[Error] Item ID '" << newNode->getItemID() << "' already exists!\n";
        delete newNode;
        return false;
    }

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    itemCount++;
    isModified = true;
    saveToFile();
    return true;
}

bool Inventory::addInventory_AtPosition(Inventory *newNode, int pos)
{
    if (pos < 1 || pos > itemCount + 1)
    {
        cout << "[Error] Invalid position! Enter between 1 and " << (itemCount + 1) << ".\n";
        delete newNode;
        return false;
    }

    if (pos == 1)
        return addInventory_Front(newNode);
    if (pos == itemCount + 1)
        return addInventory_End(newNode);

    if (searchByID(newNode->getItemID()) != NULL)
    {
        cout << "[Error] Item ID '" << newNode->getItemID() << "' already exists!\n";
        delete newNode;
        return false;
    }

    Inventory *currNode = head;
    for (int i = 1; i < pos - 1; i++)
    {
        currNode = currNode->next;
    }

    newNode->next = currNode->next;
    newNode->prev = currNode;
    currNode->next->prev = newNode;
    currNode->next = newNode;

    itemCount++;
    isModified = true;
    saveToFile();
    return true;
}

//Update stock
bool Inventory::updateInventory(string id)
{
    Inventory *currNode = searchByID(id);
    if (currNode == NULL)
    {
        cout << "[Error] Item ID '" << id << "' not found.\n";
        return false;
    }

    cout << "\nCurrent Item Details:\n";
    printTableHeader();
    currNode->displayItem();
    string newName, newCat;
    int newQty, newReorder, choice = 0;
    double newPrice;
    bool edited = false;

    cout << "-----------------------" << endl
         << " Update Inventory Menu " << endl
         << "-----------------------" << endl
         << "1. Item name" << endl
         << "2. Category" << endl
         << "3. Quantity" << endl
         << "4. Unit price" << endl
         << "5. Reorder Level" << endl
         << "0. Finish" << endl;

    bool loop = true;
    while (loop)
    {
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[Error] Invalid option. Please enter a number.\n";
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            cout << "\nEnter New Item Name (or '0' to keep [" << currNode->getItemName() << "]): ";
            getline(cin >> ws, newName);
            if (newName != "0" && newName != currNode->getItemName())
            {
                currNode->setItemName(newName);
                edited = true;
            }
            break;

        case 2:
            cout << "Enter New Category (or '0' to keep [" << currNode->getCategory() << "]): ";
            getline(cin >> ws, newCat);
            if (newCat != "0" && newCat != currNode->getCategory())
            {
                currNode->setCategory(newCat);
                edited = true;
            }
            break;

        case 3:
            do
            {
                cout << "Enter New Quantity (current: " << currNode->getQuantity() << "): ";
                cin >> newQty;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Invalid option. Please enter a number.\n";
                    continue;
                }

                if (newQty >= 0 && newQty != currNode->getQuantity())
                {
                    currNode->setQuantity(newQty);
                    edited = true;
                    break;
                }
            } while (true);
            break;

        case 4:
            do
            {
                cout << "Enter New Unit Price RM (current: " << currNode->getUnitPrice() << "): ";
                cin >> newPrice;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Invalid option. Please enter a number.\n";
                    continue;
                }
                if (newPrice >= 0 && newPrice != currNode->getUnitPrice())
                {
                    currNode->setUnitPrice(newPrice);
                    edited = true;
                    break;
                }
            } while (true);

            break;

        case 5:
            do
            {
                cout << "Enter New Reorder Level (current: " << currNode->getReorderLevel() << "): ";
                cin >> newReorder;
                if (cin.fail())
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "[Error] Invalid option. Please enter a number.\n";
                    continue;
                }
                if (newReorder >= 0 && newReorder != currNode->getReorderLevel())
                {
                    currNode->setReorderLevel(newReorder);
                    edited = true;
                    break;
                }
            } while (true);

            break;

        case 0:
            loop = false;
            break;

        default:
            cout << "Invalid choice! Please try again.\n";
        }
    }

    if (edited)
    {
        isModified = true;
        saveToFile();
        cout << "[Success] Item '" << id << "' updated and saved.\n";
    }
    else
    {
        cout << "[Notice] No changes made to item '" << id << "'. Original file unchanged.\n";
    }
    return true;
}

bool Inventory::stockInOut(string id, int amount, bool isStockIn)
{
    Inventory *currNode = searchByID(id);
    if (currNode == NULL)
    {
        cout << "[Error] Item ID '" << id << "' not found.\n";
        return false;
    }
    if (amount <= 0)
    {
        cout << "[Error] Amount must be greater than 0.\n";
        return false;
    }

    int currentQty = currNode->getQuantity();
    if (isStockIn)
    {
        currNode->setQuantity(currentQty + amount);
        cout << "[Success] Stock-In complete. New quantity: " << currNode->getQuantity() << endl;
    }
    else
    {
        if (currentQty < amount)
        {
            cout << "[Error] Insufficient stock! Current stock is only " << currentQty << ".\n";
            return false;
        }
       currNode->setQuantity(currentQty - amount);
        cout << "[Success] Stock-Out complete. New quantity: " <<  currNode->getQuantity() << endl;
    }
    isModified = true;
    saveToFile();
    return true;
}

bool Inventory::deleteInventory(string id)
{
    if (head == NULL)
    {
        cout << "[Error] Inventory list is empty.\n";
        return false;
    }

    Inventory *tempNode = searchByID(id);
    if (tempNode == NULL)
    {
        cout << "[Error] Item ID '" << id << "' not found.\n";
        return false;
    }


    // Case 1: Only 1 node in list
    if (tempNode == head && tempNode == tail)
    {
        head = NULL;
        tail = NULL;
    }
    // Case 2: Delete first node (head)
    else if (tempNode == head)
    {
        head = head->next;
        head->prev = NULL;
    }
    // Case 3: Delete last node (tail)
    else if (tempNode == tail)
    {
        tail = tail->prev;
        tail->next = NULL;
    }
    // Case 4: Delete middle node
    else
    {
        tempNode->prev->next = tempNode->next;
        tempNode->next->prev = tempNode->prev;
    }

    delete tempNode;
    itemCount--;
    isModified = true;
    saveToFile();
    cout << "[Success] Item '" << id << "' deleted from inventory.\n";
    return true;
}

//Display
void Inventory::displayAllInventory() const
{
    if (head == NULL)
    {
        cout << "[Notice] Inventory is currently empty.\n";
        return;
    }
    cout << "\n--- Forward Display (Head -> Tail) ---\n";
    printTableHeader();
    double totalValue = 0;

    Inventory *currNode = head;
    while (currNode != NULL)
    {
        currNode->displayItem();
        totalValue += currNode->getQuantity() * currNode->getUnitPrice();
        currNode = currNode->next;
    }
    cout << string(102, '-') << endl;
    cout << "Total Unique Items: " << itemCount
         << " | Total Inventory Value: RM " << fixed << setprecision(2) << totalValue << endl;
}

void Inventory::displayReverseInventory() const
{
    if (tail == NULL)
    {
        cout << "[Notice] Inventory is currently empty.\n";
        return;
    }

    cout << "\n--- Reverse Display (Tail -> Head) ---\n";
    printTableHeader();
    double totalValue = 0;

    Inventory *currNode = tail;
    while (currNode != NULL)
    {
        currNode->displayItem();
        totalValue += currNode->getQuantity() * currNode->getUnitPrice();
        currNode = currNode->prev;
    }

    cout << string(102, '-') << endl;
    cout << "Total Unique Items: " << itemCount
         << " | Total Inventory Value: RM " << fixed << setprecision(2) << totalValue << endl;
}

void Inventory::displayLowStockAlerts() const
{
    if (head == NULL)
    {
        cout << "[Notice] Inventory is currently empty.\n";
        return;
    }

    cout << "\n=== LOW STOCK ALERT REPORT (Quantity <= Reorder Level) ===\n";
    printTableHeader();
    int lowCount = 0;

    Inventory *currNode = head;
    while (currNode != NULL)
    {
        if (currNode->isLowStock())
        {
            currNode->displayItem();
            lowCount++;
        }
        currNode = currNode->next;
    }

    if (lowCount == 0)
    {
        cout << "All items are well-stocked above reorder levels.\n";
    }
    else
    {
        cout << string(102, '-') << endl;
        cout << "Total Low-Stock Items Requiring Restock: " << lowCount << endl;
    }
}

// Search Node
Inventory* Inventory::searchByID(string targetID) const
{
    Inventory *currNode = head;
    while (currNode != NULL)
    {
        if (currNode->getItemID() == targetID)
        {
            return currNode;
        }
        currNode = currNode->next;
    }
    return NULL;
}

void Inventory::linearSearch(string keyword, bool searchByCategory) const
{
   if (head == NULL)
    {
        cout << "[Notice] Inventory list is empty.\n";
        return;
    }

    string keyLower = toLower(keyword);
    int matchCount = 0;

    cout << endl;
    printTableHeader();

    Inventory *currNode = head;
    while (currNode != NULL)
    {
        string field = searchByCategory ? toLower(currNode->getCategory())
                                        : toLower(currNode->getItemName());
        if (field.find(keyLower) != string::npos)
        {
            currNode->displayItem();
            matchCount++;
        }
        currNode = currNode->next;
    }

    if (matchCount == 0)
    {
        cout << "[Result] No matching records found for '" << keyword << "'.\n";
    }
}