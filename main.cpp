#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

class Product
{
private:
    int productID;
    string productName;
    double price;
    int quantity;

public:
    Product(int id, string name, double p, int q)
    {
        productID = id;
        
        productName = name;
        price = p;
        quantity = q;
    }

    int getID() const
    {
        return productID;
    }

    int getQuantity() const
    {
        return quantity;
    }

    double getValue() const
    {
        return price * quantity;
    }

    void update(string name, double p, int q)
    {
        productName = name;
        price = p;
        quantity = q;
    }

    bool addStock(int qty)
    {
        if (qty <= 0)
            return false;

        quantity += qty;
        return true;
    }

    bool removeStock(int qty)
    {
        if (qty <= 0 || qty > quantity)
            return false;

        quantity -= qty;
        return true;
    }

    void display() const
    {
        cout << left
             << setw(10) << productID
             << setw(22) << productName
             << setw(12) << fixed << setprecision(2) << price
             << setw(10) << quantity
             << setw(12) << getValue() << endl;
    }
};

class Inventory
{
private:
    vector<Product> products;

    Product* findProduct(int id)
    {
        for (auto &p : products)
        {
            if (p.getID() == id)
                return &p;
        }

        return nullptr;
    }

    void showHeader() const
    {
        cout << "\n";
        cout << left
             << setw(10) << "ID"
             << setw(22) << "PRODUCT"
             << setw(12) << "PRICE"
             << setw(10) << "STOCK"
             << setw(12) << "VALUE" << endl;

        cout << string(66, '-') << endl;
    }

public:

    void addProduct()
    {
        int id, qty;
        double price;
        string name;

        cout << "\nEnter Product ID: ";
        cin >> id;

        if (id <= 0 || findProduct(id) != nullptr)
        {
            cout << "Invalid or Duplicate Product ID!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Product Name: ";
        getline(cin, name);

        cout << "Enter Price: ";
        cin >> price;

        cout << "Enter Quantity: ";
        cin >> qty;

        if (name.empty() || price < 0 || qty < 0)
        {
            cout << "Invalid Product Details!\n";
            return;
        }

        products.emplace_back(id, name, price, qty);

        cout << "\nProduct Added Successfully!\n";
    }

    void updateProduct()
    {
        int id, qty;
        double price;
        string name;

        cout << "\nEnter Product ID: ";
        cin >> id;

        Product* p = findProduct(id);

        if (p == nullptr)
        {
            cout << "Product Not Found!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Name: ";
        getline(cin, name);

        cout << "Enter New Price: ";
        cin >> price;

        cout << "Enter New Quantity: ";
        cin >> qty;

        if (name.empty() || price < 0 || qty < 0)
        {
            cout << "Invalid Details!\n";
            return;
        }

        p->update(name, price, qty);

        cout << "Product Updated Successfully!\n";
    }

    void searchProduct()
    {
        int id;

        cout << "\nEnter Product ID: ";
        cin >> id;

        Product* p = findProduct(id);

        if (p == nullptr)
        {
            cout << "Product Not Found!\n";
            return;
        }

        showHeader();
        p->display();
    }

    void displayInventory()
    {
        if (products.empty())
        {
            cout << "\nInventory Is Empty!\n";
            return;
        }

        showHeader();

        for (const auto &p : products)
            p.display();

        cout << string(66, '-') << endl;
    }

    void stockIn()
    {
        int id, qty;

        cout << "\nEnter Product ID: ";
        cin >> id;

        Product* p = findProduct(id);

        if (p == nullptr)
        {
            cout << "Product Not Found!\n";
            return;
        }

        cout << "Enter Stock Quantity: ";
        cin >> qty;

        if (p->addStock(qty))
            cout << "Stock Added Successfully!\n";
        else
            cout << "Invalid Quantity!\n";
    }

    void stockOut()
    {
        int id, qty;

        cout << "\nEnter Product ID: ";
        cin >> id;

        Product* p = findProduct(id);

        if (p == nullptr)
        {
            cout << "Product Not Found!\n";
            return;
        }

        cout << "Enter Quantity to Remove: ";
        cin >> qty;

        if (p->removeStock(qty))
            cout << "Stock Removed Successfully!\n";
        else
            cout << "Invalid Quantity or Insufficient Stock!\n";
    }

    void lowStockReport()
    {
        bool found = false;

        cout << "\n===== LOW STOCK ALERT =====\n";

        showHeader();

        for (const auto &p : products)
        {
            if (p.getQuantity() < 5)
            {
                p.display();
                found = true;
            }
        }

        if (!found)
            cout << "No Low Stock Products Found!\n";
    }

    void deleteProduct()
    {
        int id;

        cout << "\nEnter Product ID to Delete: ";
        cin >> id;

        for (auto it = products.begin(); it != products.end(); ++it)
        {
            if (it->getID() == id)
            {
                products.erase(it);
                cout << "Product Deleted Successfully!\n";
                return;
            }
        }

        cout << "Product Not Found!\n";
    }

    void inventorySummary()
    {
        int totalItems = 0;
        double totalValue = 0;

        for (const auto &p : products)
        {
            totalItems += p.getQuantity();
            totalValue += p.getValue();
        }

        cout << "\n===== INVENTORY SUMMARY =====\n";
        cout << "Total Products: " << products.size() << endl;
        cout << "Total Stock Units: " << totalItems << endl;
        cout << "Total Inventory Value: Rs. "
             << fixed << setprecision(2)
             << totalValue << endl;
    }
};

int main()
{
    Inventory store;
    int choice;

    do
    {
        cout << "\n";
        cout << "========================================\n";
        cout << "       SMART INVENTORY MANAGEMENT       \n";
        cout << "========================================\n";

        cout << "1.  Add New Product\n";
        cout << "2.  Update Product\n";
        cout << "3.  Search Product\n";
        cout << "4.  Display All Products\n";
        cout << "5.  Stock In\n";
        cout << "6.  Stock Out\n";
        cout << "7.  Low Stock Alert\n";
        cout << "8.  Delete Product\n";
        cout << "9.  Inventory Summary\n";
        cout << "10. Exit\n";

        cout << "----------------------------------------\n";
        cout << "Enter Your Choice: ";

        if (!(cin >> choice))
        {
            cout << "Invalid Input! Please Enter a Number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice)
        {
            case 1:
                store.addProduct();
                break;

            case 2:
                store.updateProduct();
                break;

            case 3:
                store.searchProduct();
                break;

            case 4:
                store.displayInventory();
                break;

            case 5:
                store.stockIn();
                break;

            case 6:
                store.stockOut();
                break;

            case 7:
                store.lowStockReport();
                break;

            case 8:
                store.deleteProduct();
                break;

            case 9:
                store.inventorySummary();
                break;

            case 10:
                cout << "\nThank You For Using Smart Inventory System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 10);

    return 0;
}