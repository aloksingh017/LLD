// #include <iostream>
// #include <vector>
// using namespace std;

// // Product class representing any item of any E-commerce

// class Product
// {
// public:
//     string name;
//     double price;

//     Product(string name, double price)
//     {
//         this->name = name;
//         this->price = price;
//     }
// };

// class ShoppingCart
// {
// private:
//     vector<Product *> products;

// public:
//     void addProduct(Product *p)
//     {
//         products.push_back(p);
//     }
//     const vector<Product *> &getProducts()
//     {
//         return products;
//     }

//     // 1. Calculating total price of products in the cart
//     double calculateTotal()
//     {
//         double total = 0;
//         for (auto p : products)
//         {
//             total += p->price;
//         }
//         return total;
//     }
//     // 2. Violation of SRP: Generating invoice for the products in the cart
//     void printInvoice()
//     {
//         cout << "Shopping Cart invoice" << endl;
//         for (auto p : products)
//         {
//             cout << p->name << " : $" << p->price << endl;
//         }
//     }

//     // 3. Violation of SRP: Saving cart details to a file
//     void saveToDatabase()
//     {
//         cout << "Saving shopping cart to database..." << endl;
//     }
// };

// int main()
// {
//     ShoppingCart *cart = new ShoppingCart();
//     cart->addProduct(new Product("Laptop", 50000));
//     cart->addProduct(new Product("mouse", 500));

//     cart->printInvoice();
//     cart->saveToDatabase();
// }

#include <iostream>
#include <vector>
using namespace std;

// Product class representing any iteam in E-Commerce

class Product
{
public:
    string name;
    double price;

    Product(string name, double price)
    {
        this->name = name;
        this->price = price;
    }
};

class ShoppingCart
{
private:
    vector<Product *> products;

public:
    void addProducts(Product *p)
    {
        products.push_back(p);
    }
    vector<Product *> getProduct()
    {
        return products;
    }

    // Calculate total price in cart
    double calculateTotal()
    {
        double total = 0;
        for (auto p : products)
        {
            total += p->price;
        }
        return total;
    }
};

class ShoppingCartPrinter
{
private:
    ShoppingCart *cart;

public:
    ShoppingCartPrinter(ShoppingCart *cart)
    {
        this->cart = cart;
    }
    void printInvoice()
    {
        cout << "Shopping Cart Invoice" << endl;
        for (auto p : cart->getProduct())
        {
            cout << p->name << " : $" << p->price << endl;
        }
        cout << "Total: $" << cart->calculateTotal() << endl;
    }
};

class ShoppingCartStorage
{
private:
    ShoppingCart *cart;

public:
    ShoppingCartStorage(ShoppingCart *cart)
    {
        this->cart = cart;
    }
    void saveToDatabase()
    {
        cout << "Saving shopping cart to database..." << endl;
    }
};

int main()
{
    ShoppingCart *cart = new ShoppingCart();
    cart->addProducts(new Product("Laptop", 50000));
    cart->addProducts(new Product("Mouse", 500));

    ShoppingCartPrinter *printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    return 0;
}