#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>

using namespace std;

class Inventory
{
private:
    string itemID;
    string itemName;
    string category;
    int quantity;
    double unitPrice;
    int reorderLevel;

    Inventory *head;
    Inventory *tail;
    int itemCount;
    string fileName;
    bool isModified;

    string toLower(string s) const;

public:
    Inventory *next;
    Inventory *prev;

    Inventory();
    Inventory(string file);
    Inventory(string id, string name, string cat, int qty, double price, int reorder);
    ~Inventory();

    string getItemID() const;
    string getItemName() const;
    string getCategory() const;
    int getQuantity() const;
    double getUnitPrice() const;
    int getReorderLevel() const;
    string getFileName() const;
    bool getIsModified() const;
    int getItemCount() const;

    void setItemName(string name);
    void setCategory(string cat);
    void setQuantity(int qty);
    void setUnitPrice(double price);
    void setReorderLevel(int level);

    bool isLowStock() const;
    void displayItem() const;
    void printTableHeader() const;

    bool loadFromFile();
    bool saveToFile();

    bool addInventory_Front(Inventory *newNode);
    bool addInventory_End(Inventory *newNode);
    bool addInventory_AtPosition(Inventory *newNode, int pos);
    bool deleteInventory(string id);

    bool updateInventory(string id);
    Inventory *searchByID(string targetID) const;
    void linearSearch(string keyword, bool searchByCategory) const;
    bool stockInOut(string id, int amount, bool isStockIn);

    void displayAllInventory() const;
    void displayReverseInventory() const;
    void displayLowStockAlerts() const;
};

#endif