#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <limits>

using namespace std;

class Dev {
protected:
    int id;
    string brand;
    string model;
    double price;
    int stock;

public:
    Dev(int id, const string& brand, const string& model, double price, int stock)
        : id(id), brand(brand), model(model), price(price), stock(stock) {
    }

    virtual ~Dev() {}

    int getId() const { return id; }
    string getBrand() const { return brand; }
    string getModel() const { return model; }
    double getPrice() const { return price; }
    int getStock() const { return stock; }

    void setCommonInfo(const string& newBrand, const string& newModel, double newPrice, int newStock) {
        brand = newBrand;
        model = newModel;
        price = newPrice;
        stock = newStock;
    }

    bool sellUnit(int qty) {
        if (qty <= 0) {
            cout << "Invalid quantity.\n";
            return false;
        }
        if (qty > stock) {
            cout << "Not enough stock.\n";
            return false;
        }
        stock -= qty;
        cout << "Sale completed successfully.\n";
        return true;
    }

    virtual string getTypeName() const = 0;
    virtual void displayInfo() const = 0;
    virtual void editDetails() = 0;
    virtual string serialize() const = 0;
};

class Laptop : public Dev {
private:
    string cpu;
    string ram;

public:
    Laptop(int id, const string& brand, const string& model, double price, int stock,
        const string& cpu, const string& ram)
        : Dev(id, brand, model, price, stock), cpu(cpu), ram(ram) {
    }

    string getTypeName() const override { return "LAPTOP"; }

    void displayInfo() const override {
        cout << "[Laptop #" << id << "] " << brand << " " << model
            << " | CPU: " << cpu << " | RAM: " << ram
            << " | Price: " << price << " | Stock: " << stock << "\n";
    }

    void editDetails() override {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "New CPU (current: " << cpu << "): ";
        getline(cin, cpu);
        cout << "New RAM (current: " << ram << "): ";
        getline(cin, ram);
    }

    string serialize() const override {
        return "LAPTOP|" + to_string(id) + "|" + brand + "|" + model + "|" +
            to_string(price) + "|" + to_string(stock) + "|" + cpu + "|" + ram;
    }
};

class Smartphone : public Dev {
private:
    string screen;
    string storage;

public:
    Smartphone(int id, const string& brand, const string& model, double price, int stock,
        const string& screen, const string& storage)
        : Dev(id, brand, model, price, stock), screen(screen), storage(storage) {
    }

    string getTypeName() const override { return "PHONE"; }

    void displayInfo() const override {
        cout << "[Phone #" << id << "] " << brand << " " << model
            << " | Screen: " << screen << " | Storage: " << storage
            << " | Price: " << price << " | Stock: " << stock << "\n";
    }

    void editDetails() override {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "New Screen (current: " << screen << "): ";
        getline(cin, screen);
        cout << "New Storage (current: " << storage << "): ";
        getline(cin, storage);
    }

    string serialize() const override {
        return "PHONE|" + to_string(id) + "|" + brand + "|" + model + "|" +
            to_string(price) + "|" + to_string(stock) + "|" + screen + "|" + storage;
    }
};

int readIntInRange(const string& prompt, int minVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal) {
            return value;
        }
        cout << "Invalid input. Enter a number >= " << minVal << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0.0) {
            return value;
        }
        cout << "Invalid input. Enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readNonEmptyLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Input cannot be empty.\n";
    }
}

class Store {
private:
    vector<Dev*> devices;
    double totalRevenue = 0.0;

public:
    ~Store() {
        for (size_t i = 0; i < devices.size(); i++) {
            delete devices[i];
        }
        devices.clear();
    }

    bool isIdExists(int id) const {
        return findById(id) != nullptr;
    }

    void addDevice(Dev* d, bool verbose = true) {
        if (d == nullptr) return;
        if (isIdExists(d->getId())) {
            if (verbose) cout << "Error: ID " << d->getId() << " already exists.\n";
            delete d;
            return;
        }
        devices.push_back(d);
        if (verbose) cout << "Device added successfully.\n";
    }

    void showAllDevices() const {
        if (devices.empty()) {
            cout << "No devices in store.\n";
            return;
        }
        for (size_t i = 0; i < devices.size(); i++) {
            devices[i]->displayInfo();
        }
    }

    Dev* findById(int id) const {
        for (size_t i = 0; i < devices.size(); i++) {
            if (devices[i]->getId() == id) {
                return devices[i];
            }
        }
        return nullptr;
    }

    void findByBrand(const string& brand) const {
        bool found = false;
        for (size_t i = 0; i < devices.size(); i++) {
            if (devices[i]->getBrand() == brand) {
                devices[i]->displayInfo();
                found = true;
            }
        }
        if (!found) {
            cout << "No devices found for brand: " << brand << "\n";
        }
    }

    bool sellDevice(int id, int qty) {
        Dev* d = findById(id);
        if (d == nullptr) {
            cout << "Device not found.\n";
            return false;
        }
        if (d->sellUnit(qty)) {
            totalRevenue += d->getPrice() * qty;
            return true;
        }
        return false;
    }

    bool editDevice(int id) {
        Dev* d = findById(id);
        if (d == nullptr) {
            cout << "Device not found.\n";
            return false;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string brand = readNonEmptyLine("New Brand: ");
        string model = readNonEmptyLine("New Model: ");
        double price = readPositiveDouble("New Price: ");
        int stock = readIntInRange("New Stock: ", 0);

        d->setCommonInfo(brand, model, price, stock);
        d->editDetails();
        cout << "Device updated successfully.\n";
        return true;
    }

    bool deleteDevice(int id) {
        for (size_t i = 0; i < devices.size(); i++) {
            if (devices[i]->getId() == id) {
                delete devices[i];
                devices.erase(devices.begin() + i);
                cout << "Device deleted successfully.\n";
                return true;
            }
        }
        cout << "Device not found.\n";
        return false;
    }

    double getTotalRevenue() const {
        return totalRevenue;
    }

    bool saveToFile(const string& filename) const {
        ofstream out(filename);
        if (!out.is_open()) {
            cout << "Failed to open file for saving.\n";
            return false;
        }

        out << "REVENUE|" << totalRevenue << "\n";
        for (size_t i = 0; i < devices.size(); i++) {
            out << devices[i]->serialize() << "\n";
        }
        out.close();
        return true;
    }

    bool loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in.is_open()) {
            return false;
        }

        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;

            vector<string> parts;
            stringstream ss(line);
            string token;
            while (getline(ss, token, '|')) {
                parts.push_back(token);
            }

            if (parts[0] == "REVENUE" && parts.size() >= 2) {
                totalRevenue = stod(parts[1]);
            }
            else if (parts[0] == "LAPTOP" && parts.size() >= 8) {
                int id = stoi(parts[1]);
                double price = stod(parts[4]);
                int stock = stoi(parts[5]);
                addDevice(new Laptop(id, parts[2], parts[3], price, stock, parts[6], parts[7]), false);
            }
            else if (parts[0] == "PHONE" && parts.size() >= 8) {
                int id = stoi(parts[1]);
                double price = stod(parts[4]);
                int stock = stoi(parts[5]);
                addDevice(new Smartphone(id, parts[2], parts[3], price, stock, parts[6], parts[7]), false);
            }
        }
        in.close();
        return true;
    }
};

void runMenu(Store& store, const string& dataFile) {
    while (true) {
        cout << "\n=== Device Store Menu ===\n"
            << "1. Add Device\n"
            << "2. Show All Devices\n"
            << "3. Search by ID\n"
            << "4. Search by Brand\n"
            << "5. Sell Device\n"
            << "6. Edit Device\n"
            << "7. Delete Device\n"
            << "8. Show Total Revenue\n"
            << "9. Save Now\n"
            << "0. Save & Exit\n";

        int choice = readIntInRange("Choose an option: ", 0);

        if (choice == 0) {
            store.saveToFile(dataFile);
            cout << "Data saved. Exiting...\n";
            break;
        }

        switch (choice) {
        case 1: {
            int type = readIntInRange("Type (1 = Laptop, 2 = Smartphone): ", 1);
            int id = readIntInRange("ID: ", 1);
            if (store.isIdExists(id)) {
                cout << "ID already exists. Try another ID.\n";
                break;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string brand = readNonEmptyLine("Brand: ");
            string model = readNonEmptyLine("Model: ");
            double price = readPositiveDouble("Price: ");
            int stock = readIntInRange("Stock: ", 0);
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (type == 1) {
                string cpu = readNonEmptyLine("CPU: ");
                string ram = readNonEmptyLine("RAM: ");
                store.addDevice(new Laptop(id, brand, model, price, stock, cpu, ram));
            }
            else if (type == 2) {
                string screen = readNonEmptyLine("Screen: ");
                string storage = readNonEmptyLine("Storage: ");
                store.addDevice(new Smartphone(id, brand, model, price, stock, screen, storage));
            }
            else {
                cout << "Invalid device type.\n";
            }
            break;
        }
        case 2:
            store.showAllDevices();
            break;
        case 3: {
            int id = readIntInRange("Enter ID: ", 1);
            Dev* d = store.findById(id);
            if (d == nullptr) cout << "Device not found.\n";
            else d->displayInfo();
            break;
        }
        case 4: {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            string brand = readNonEmptyLine("Enter Brand: ");
            store.findByBrand(brand);
            break;
        }
        case 5: {
            int id = readIntInRange("Enter ID: ", 1);
            int qty = readIntInRange("Quantity to sell: ", 1);
            store.sellDevice(id, qty);
            break;
        }
        case 6: {
            int id = readIntInRange("Enter ID to edit: ", 1);
            store.editDevice(id);
            break;
        }
        case 7: {
            int id = readIntInRange("Enter ID to delete: ", 1);
            store.deleteDevice(id);
            break;
        }
        case 8:
            cout << "Total Revenue: " << store.getTotalRevenue() << "\n";
            break;
        case 9:
            if (store.saveToFile(dataFile)) cout << "Saved successfully.\n";
            break;
        default:
            cout << "Invalid option.\n";
            break;
        }
    }
}

int main() {
    const string dataFile = "store_data.txt";
    Store store;
    store.loadFromFile(dataFile);
    runMenu(store, dataFile);
    return 0;
}