#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

class Item {
private:
    int id;
    string name;
    int quantity;
    double price;

public:
    Item(int id, string name, int quantity, double price)
        : id(id), name(name), quantity(quantity), price(price) {}

    int getId() const { return id; }
    string getName() const { return name; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    string toString() const {
        stringstream ss;
        ss << "ID: " << id
           << " | Name: " << name
           << " | Quantity: " << quantity
           << " | Price: $" << price;
        return ss.str();
    }
};

vector<Item> inventory;

void saveToFile() {
    ofstream file("inventory.txt");

    for (const Item &item : inventory) {
        file << item.getId() << ","
             << item.getName() << ","
             << item.getQuantity() << ","
             << item.getPrice() << endl;
    }

    file.close();
}

void loadFromFile() {
    ifstream file("inventory.txt");
    if (!file) return;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, name, quantityStr, priceStr;

        getline(ss, idStr, ',');
        getline(ss, name, ',');
        getline(ss, quantityStr, ',');
        getline(ss, priceStr, ',');

        int id = stoi(idStr);
        int quantity = stoi(quantityStr);
        double price = stod(priceStr);

        inventory.push_back(Item(id, name, quantity, price));
    }

    file.close();
}

void addItem() {
    int id, quantity;
    string name;
    double price;

    cout << "\nEnter Item ID: ";
    cin >> id;

    for (const Item &item : inventory) {
        if (item.getId() == id) {
            cout << "Item ID already exists.\n";
            return;
        }
    }

    cout << "Enter Item Name: ";
    cin >> name;

    cout << "Enter Quantity: ";
    cin >> quantity;

    cout << "Enter Price: ";
    cin >> price;

    inventory.push_back(Item(id, name, quantity, price));
    saveToFile();

    cout << "Item successfully added.\n";
}

void viewItems() {
    if (inventory.empty()) {
        cout << "\nNo items in inventory.\n";
        return;
    }

    cout << "\nInventory List:\n";
    for (const Item &item : inventory) {
        cout << item.toString() << endl;
    }
}

void searchItem() {
    int id;
    cout << "\nEnter Item ID to search: ";
    cin >> id;

    for (const Item &item : inventory) {
        if (item.getId() == id) {
            cout << "Item Found:\n";
            cout << item.toString() << endl;
            return;
        }
    }

    cout << "Item not found.\n";
}

int main() {
    loadFromFile();

    int choice;

    while (true) {
        cout << "\n====== Inventory Tracking System ======\n";
        cout << "1. Add Item\n";
        cout << "2. View Items\n";
        cout << "3. Search Item\n";
        cout << "4. Exit\n";
        cout << "Select option: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addItem();
                break;
            case 2:
                viewItems();
                break;
            case 3:
                searchItem();
                break;
            case 4:
                cout << "Exiting system.\n";
                return 0;
            default:
                cout << "Invalid option.\n";
        }
    }
}