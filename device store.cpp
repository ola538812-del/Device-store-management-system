#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Dev
{
private:
    int id;
    string brand;
    string model;
    double price;
    int stock;
public:
    void setPrice(double newPrice)
    {
        if (newPrice >= 0)
        {
            price = newPrice;

        }
        else
        {
            cout << "price cannot be negative. Set to 0.\n";
            price = 0;
        }
    }
    void setStock(int newStock)
    {
        if (newStock >= 0)
        {
            stock = newStock;

        }
        else
        {
            cout << " Stock cannot be negative. Set to 0.\n";
            stock = 0;
        }
    }

    Dev(int id, string brand, string model, double price, int stock)
    {
        this->id = id;
        this->brand = brand;
        this->model = model;
        setPrice(price);
        setStock(stock);
    }
    virtual ~Dev() {}
    int getId() const { return id; }
    string getBrand()const { return brand; }
    string getModel()const { return model; }
    double getPrice()const { return price; }
    int getStock()const { return stock; }


    bool sellUnit(int qty)
    {
        if (qty <= 0)
        {
            cout << "Invalid quantity .\n";
            return false;
        }
        if (qty > stock)
        {
            cout << "Not enough stock .\n";
            return false;
        }
        stock -= qty;
        return true;
    }
    virtual void displayInfo() const
    {
        cout << "[" << id << "]" << brand << " " << model
            << "| price: " << price
            << "| stock: " << stock << endl;
    }

};
class Laptop : public Dev {
private:
    int ramGB;
    string processor;

public:
    Laptop(int id, string brand, string model, double price, int stock,
        int ramGB, string processor)
        : Dev(id, brand, model, price, stock), ramGB(ramGB), processor(processor) {
    }

    void displayInfo() const override {
        cout << "[Laptop #" << getId() << "] " << getBrand() << " " << getModel()
            << " | CPU: " << processor
            << " | RAM: " << ramGB << "GB"
            << " | Price: " << getPrice()
            << " | Stock: " << getStock() << endl;
    }
};
class Smartphone : public Dev {
private:
    int storageGB;
    double screenSize;

public:
    Smartphone(int id, string brand, string model, double price, int stock,
        int storageGB, double screenSize)
        : Dev(id, brand, model, price, stock), storageGB(storageGB), screenSize(screenSize) {
    }

    void displayInfo() const override {
        cout << "[Phone #" << getId() << "] " << getBrand() << " " << getModel()
            << " | Screen: " << screenSize << "_inch"
            << " | Storage: " << storageGB << "GB"
            << " | Price: " << getPrice()
            << " | Stock: " << getStock() << endl;
    }
};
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

    void addDevice(Dev* d) {
        if (d != nullptr) {
            devices.push_back(d);
        }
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

    double getTotalRevenue() const {
        return totalRevenue;
    }
};
int main()
{
   Store store;

   store.addDevice(new Laptop(1, "Dell", "XPS 15", 45000, 5, 16, "Core i7"));
   store.addDevice(new Smartphone(2, "Samsung", "S24", 35000, 10, 256, 6.2));

   cout << "--- All Devices ---\n";
   store.showAllDevices();

    cout << "\n--- Selling 2 units of ID 1 ---\n";
    if (store.sellDevice(1, 2))
    {
            cout << "Sale completed successfully.\n";
    }

    cout << "\n--- Selling 20 units of ID 2 ---\n";
    store.sellDevice(2, 20);

    cout << "\n--- Selling invalid ID 99 ---\n";
    store.sellDevice(99, 1);

    cout << "\n--- Updated Devices ---\n";
    store.showAllDevices();

    cout << "\nTotal Revenue: " << store.getTotalRevenue() << endl;

    cout << "\n--- Searching for Dell ---\n";
    store.findByBrand("Dell");

    cout << "\n--- Searching for Apple ---\n";
    store.findByBrand("Apple");

     return 0;
}






  


        