#ifndef CART_H
#define CART_H

#include <iostream>
#include <vector>
#include "../models/Restaurant.h"
#include "../models/MenuItem.h"
using namespace std;
class Cart
{
private:
    Restaurant *restaurant;
    vector<MenuItem> items;

public:
    Cart()
    {
        restaurant = nullptr;
    }
    void addItem(const MenuItem &item)
    {
        if (!restaurant)
        {
            cout << "Please select a restaurant first." << endl;
            return;
        }
        items.push_back(item);
    }
    double getTotalCost() const
    {
        double sum = 0;
        for (const auto &it : items)
        {
            sum += it.getPrice();
        }
        return sum;
    }
    bool isEmpty() const
    {
        return (!restaurant || items.empty());
    }

    void clear()
    {
        items.clear();
        restaurant = nullptr;
    }

    // Getters and Setters
    void setRestaurant(Restaurant *r)
    {
        restaurant = r;
    }

    Restaurant *getRestaurant() const
    {
        return restaurant;
    }

    const vector<MenuItem> &getItems() const
    {
        return items;
    }
};
#endif // CART_H