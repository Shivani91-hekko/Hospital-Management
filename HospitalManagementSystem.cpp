#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <limits>
#include <sstream>

using namespace std;

// -------------------- Custom Exception --------------------
class StoreException : public runtime_error {
public:
    explicit StoreException(const string& message) : runtime_error(message) {}
};

// -------------------- Medicine Structure --------------------
struct Medicine {
    int id;
    string name;
    int quantity;
    double price;
    string expiryDate;

    Medicine() : id(0), quantity(0), price(0.0) {}
    Medicine(int i, const string& n, int q, double p, const string& e)
        : id(i), name(n), quantity(q), price(p), expiryDate(e) {}

    int getId() const { return id; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    void display() const {
        cout << left << setw(8) << id << setw(22) << name
             << setw(12) << quantity << setw(12) << fixed << setprecision(2)
             << price << expiryDate << '\n';
    }
};

// -------------------- Equipment Class --------------------
class Equipment {
private:
    int id;
    string name;
    int quantity;
    double price;
    string department;

public:
    Equipment() : id(0), quantity(0), price(0.0) {}
    Equipment(int i, const string& n, int q, double p, const string& d)
        : id(i), name(n), quantity(q), price(p), department(d) {}

    int getId() const { return id; }
    int getQuantity() const { return quantity; }
    double getPrice() const { return price; }

    void setName(const string& value) { name = value; }
    void setQuantity(int value) { quantity = value; }
    void setPrice(double value) { price = value; }
    void setDepartment(const string& value) { department = value; }

    void display() const {
        cout << left << setw(8) << id << setw(22) << name
             << setw(12) << quantity << setw(12) << fixed << setprecision(2)
             << price << department << '\n';
    }
};

// -------------------- Class Template: Store<T> --------------------
template <typename T>
class Store {
private:
    T* items;
    int capacity;
    int count;

    void resize() {
        int newCapacity = capacity * 2;
        cout << "\n[Store] Capacity reached!\n";
        cout << "[Store] Resizing storage from " << capacity
             << " to " << newCapacity << ".\n";

        T* newItems = new T[newCapacity];
        for (int i = 0; i < count; ++i) {
            newItems[i] = items[i];
        }
        delete[] items;
        items = newItems;
        capacity = newCapacity;
        cout << "[Store] Existing records transferred successfully.\n";
    }

public:
    explicit Store(int initialCapacity = 2)
        : items(nullptr), capacity(initialCapacity > 0 ? initialCapacity : 2), count(0) {
        items = new T[capacity];
        cout << "[Store] Initial capacity: " << capacity << '\n';
    }

    // Deep-copy constructor: each Store owns its own array.
    Store(const Store& other)
        : items(new T[other.capacity]), capacity(other.capacity), count(other.count) {
        for (int i = 0; i < count; ++i) items[i] = other.items[i];
    }

    // Deep-copy assignment operator.
    Store& operator=(const Store& other) {
        if (this != &other) {
            T* newItems = new T[other.capacity];
            for (int i = 0; i < other.count; ++i) newItems[i] = other.items[i];
            delete[] items;
            items = newItems;
            capacity = other.capacity;
            count = other.count;
        }
        return *this;
    }

    ~Store() {
        delete[] items;
        cout << "[Store] Memory released successfully.\n";
    }

    void add(const T& item) {
        if (count == capacity) resize();
        items[count++] = item;
        cout << "[Store] " << item.getId() << " added successfully.\n";
    }

    void remove(int index) {
        if (count == 0) throw StoreException("Cannot remove: inventory is empty.");
        if (index < 0 || index >= count)
            throw StoreException("Invalid index. Valid indexes are 0 to " + to_string(count - 1) + ".");
        for (int i = index; i < count - 1; ++i) items[i] = items[i + 1];
        --count;
        cout << "[Store] Record at index " << index << " removed successfully.\n";
    }

    int search(int id) const {
        if (id <= 0) throw StoreException("Search ID must be a positive number.");
        for (int i = 0; i < count; ++i) {
            if (items[i].getId() == id) return i;
        }
        return -1;
    }

    void display() const {
        if (count == 0) {
            cout << "Inventory is empty.\n";
            return;
        }
        cout << left << setw(8) << "ID" << setw(22) << "Name"
             << setw(12) << "Quantity" << setw(12) << "Price" << "Extra Details\n";
        cout << string(75, '-') << '\n';
        for (int i = 0; i < count; ++i) {
            cout << "[" << i << "] ";
            items[i].display();
        }
    }

    int size() const { return count; }
    const T& at(int index) const {
        if (index < 0 || index >= count) throw StoreException("Invalid item index.");
        return items[index];
    }
};

// -------------------- Function Templates --------------------
template <typename T>
const T* findHighestQuantity(const Store<T>& store) {
    if (store.size() == 0) return nullptr;
    const T* best = &store.at(0);
    for (int i = 1; i < store.size(); ++i)
        if (store.at(i).getQuantity() > best->getQuantity()) best = &store.at(i);
    return best;
}

template <typename T>
const T* findLowestPrice(const Store<T>& store) {
    if (store.size() == 0) return nullptr;
    const T* cheapest = &store.at(0);
    for (int i = 1; i < store.size(); ++i)
        if (store.at(i).getPrice() < cheapest->getPrice()) cheapest = &store.at(i);
    return cheapest;
}

// -------------------- Input Helpers --------------------
int readInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        char extra;
        if (ss >> value && !(ss >> extra)) return value;
        cout << "Please enter a valid whole number.\n";
    }
}

double readDouble(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        getline(cin, line);
        stringstream ss(line);
        double value;
        char extra;
        if (ss >> value && !(ss >> extra) && value >= 0) return value;
        cout << "Please enter a valid non-negative amount.\n";
    }
}

string readText(const string& prompt) {
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

// -------------------- Inventory Operations --------------------
void addMedicine(Store<Medicine>& medicines) {
    int id = readInt("Medicine ID: ");
    if (id <= 0 || medicines.search(id) != -1) {
        cout << "ID must be positive and unique in the medicine inventory.\n";
        return;
    }
    string name = readText("Medicine name: ");
    int quantity = readInt("Quantity: ");
    double price = readDouble("Price per unit: ");
    string expiry = readText("Expiry date (e.g. 12/2027): ");
    if (quantity < 0) { cout << "Quantity cannot be negative.\n"; return; }
    medicines.add(Medicine(id, name, quantity, price, expiry));
}

void addEquipment(Store<Equipment>& equipment) {
    int id = readInt("Equipment ID: ");
    if (id <= 0 || equipment.search(id) != -1) {
        cout << "ID must be positive and unique in the equipment inventory.\n";
        return;
    }
    string name = readText("Equipment name: ");
    int quantity = readInt("Quantity: ");
    double price = readDouble("Price per unit: ");
    string department = readText("Department: ");
    if (quantity < 0) { cout << "Quantity cannot be negative.\n"; return; }
    equipment.add(Equipment(id, name, quantity, price, department));
}

template <typename T>
void searchAndDisplay(const Store<T>& store, int id) {
    int index = store.search(id);
    if (index == -1) cout << "No record found with ID " << id << ".\n";
    else {
        cout << "Record found at index " << index << ":\n";
        store.at(index).display();
    }
}

template <typename T>
void showHighest(const Store<T>& store, const string& label) {
    const T* item = findHighestQuantity(store);
    if (!item) cout << label << " inventory is empty.\n";
    else { cout << label << " with highest quantity:\n"; item->display(); }
}

template <typename T>
void showLowest(const Store<T>& store, const string& label) {
    const T* item = findLowestPrice(store);
    if (!item) cout << label << " inventory is empty.\n";
    else { cout << label << " with lowest price:\n"; item->display(); }
}

void medicineMenu(Store<Medicine>& medicines) {
    while (true) {
        cout << "\n--- MEDICINE INVENTORY ---\n1. Add medicine\n2. Display medicines\n3. Search medicine by ID\n4. Remove medicine by index\n5. Back\n";
        int choice = readInt("Enter choice: ");
        try {
            if (choice == 1) addMedicine(medicines);
            else if (choice == 2) medicines.display();
            else if (choice == 3) searchAndDisplay(medicines, readInt("Enter medicine ID: "));
            else if (choice == 4) medicines.remove(readInt("Enter index to remove (see display indexes): "));
            else if (choice == 5) return;
            else cout << "Invalid menu choice.\n";
        } catch (const StoreException& e) { cout << "Error: " << e.what() << '\n'; }
    }
}

void equipmentMenu(Store<Equipment>& equipment) {
    while (true) {
        cout << "\n--- MEDICAL EQUIPMENT INVENTORY ---\n1. Add equipment\n2. Display equipment\n3. Search equipment by ID\n4. Remove equipment by index\n5. Back\n";
        int choice = readInt("Enter choice: ");
        try {
            if (choice == 1) addEquipment(equipment);
            else if (choice == 2) equipment.display();
            else if (choice == 3) searchAndDisplay(equipment, readInt("Enter equipment ID: "));
            else if (choice == 4) equipment.remove(readInt("Enter index to remove (see display indexes): "));
            else if (choice == 5) return;
            else cout << "Invalid menu choice.\n";
        } catch (const StoreException& e) { cout << "Error: " << e.what() << '\n'; }
    }
}

int main() {
    cout << "========================================\n";
    cout << "       HOSPITAL MANAGEMENT SYSTEM\n";
    cout << "   Template-Based Inventory Management\n";
    cout << "========================================\n";

    Store<Medicine> medicines(2);
    Store<Equipment> equipment(2);

    while (true) {
        cout << "\n=============== MAIN MENU ===============\n"
             << "1. Medicine Inventory Management\n"
             << "2. Medical Equipment Management\n"
             << "3. Display All Inventory\n"
             << "4. Find Item with Highest Quantity\n"
             << "5. Find Item with Lowest Price\n"
             << "6. Search Inventory by ID\n"
             << "7. Remove Inventory Item\n"
             << "8. Exit\n";
        int choice = readInt("Enter your choice: ");
        try {
            switch (choice) {
                case 1: medicineMenu(medicines); break;
                case 2: equipmentMenu(equipment); break;
                case 3:
                    cout << "\nMEDICINES\n"; medicines.display();
                    cout << "\nEQUIPMENT\n"; equipment.display();
                    break;
                case 4:
                    showHighest(medicines, "Medicine");
                    showHighest(equipment, "Equipment");
                    break;
                case 5:
                    showLowest(medicines, "Medicine");
                    showLowest(equipment, "Equipment");
                    break;
                case 6: {
                    int id = readInt("Enter ID to search: ");
                    cout << "Medicine inventory: ";
                    int mi = medicines.search(id);
                    if (mi == -1) cout << "not found.\n";
                    else { cout << "found at index " << mi << ":\n"; medicines.at(mi).display(); }
                    cout << "Equipment inventory: ";
                    int ei = equipment.search(id);
                    if (ei == -1) cout << "not found.\n";
                    else { cout << "found at index " << ei << ":\n"; equipment.at(ei).display(); }
                    break;
                }
                case 7: {
                    cout << "1. Remove medicine\n2. Remove equipment\n";
                    int type = readInt("Choose inventory: ");
                    int index = readInt("Enter index to remove: ");
                    if (type == 1) medicines.remove(index);
                    else if (type == 2) equipment.remove(index);
                    else cout << "Invalid inventory choice.\n";
                    break;
                }
                case 8:
                    cout << "Exiting system. Stores will release their allocated memory.\n";
                    return 0;
                default: cout << "Invalid menu choice. Please select 1-8.\n";
            }
        } catch (const StoreException& e) {
            cout << "Error: " << e.what() << '\n';
        }
    }
}
