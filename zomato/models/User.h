#ifndef USER.H
#define USER .H

#include <string>

#include "Cart.h"

using namespace std;

class User
{
private:
    int userID;
    string name;
    string address;
    Cart *cart;

public:
    User(int userID, const string &name, const string &address)
    {
        this->userID = userID;
        this->name = name;
        this->address = address;
        cart = new Cart();
    }
    ~User()
    {
        delete cart;
    }

    // Getters and Setters
    string getName() const
    {
        return name;
    }

    void setName(const string &n)
    {
        name = n;
    }

    string getAddress() const
    {
        return address;
    }

    void setAddress(const string &a)
    {
        address = a;
    }

    Cart *getCart() const
    {
        return cart;
    }
};
#endif // USER.H