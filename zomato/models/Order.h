#ifndef ORDER.H
#define ORDER .H

#include <iostream>
#include <vector>
#include <string>
#include "User.h"
#include "Restaurant.h"
#include "MenuItem.h"
#include "../strategies/PaymentStrategy.h"

using namespace std;

class Order
{
protected:
    static int nextOrderID;
    int orderID;
    User *user;
    Restaurant *restaurant;
    vector<MenuItem> items;
    PaymentStrategy *paymentStrategy;
    double total;
    string scheduled;

public:
    Order()
    {
        user = nullptr;
        restaurant = nullptr;
        paymentStrategy = nullptr;
        total = 0.0;
        scheduled = "";
        orderID = ++nextOrderID;
    }

    virtual ~Order()
    {
        delete paymentStrategy;
    }

    bool processPayment()
    {
        if (paymentStrategy)
        {
            paymentStrategy->pay(total);
        }
        else
        {
            cout << "No payment strategy set!" << endl;
            return false;
        }
    }
    virtual string getType() const = 0;

    int getOrderID() const
    {
        return orderID;
    }
    void setUser(User *u)
    {
        user = u;
    }
    User *getUser() const
    {
        return user;
    }
    void setRestaurant(Restaurant *r)
    {
        restaurant = r;
    }
    Restaurant *getRestaurant() const
    {
        return restaurant;
    }

    void setItems(const vector<MenuItem> &i)
    {
        items = i;
        total = 0.0;
        for (auto &it : i)
        {
            total += it.getPrice();
        }
    }
    const vector<MenuItem> &getItems() const
    {
        return items;
    }

    void setPaymentStrategy(PaymentStrategy *p)
    {
        paymentStrategy = p;
    }

    void setScheduled(const string &s)
    {
        scheduled = s;
    }

    string getScheduled() const
    {
        return scheduled;
    }

    double getTotal() const
    {
        return total;
    }

    void setTotal(int total)
    {
        this->total = total;
    }
};

int Order::nextOrderID = 0;
#endif