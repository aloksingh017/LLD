#ifndef PICKUPORDER_H
#define PICKUPORDER_H

#include "Order.h"
class PickupOrder : public Order
{
private:
    string restaurantAddress;

public:
    PickupOrder()
    {
        restaurantAddress = "";
    }
    string getType() const override
    {
        return "Pickup";
    }
    void setRestaurantAddress(const string &address)
    {
        restaurantAddress = address;
    }
    string getRestaurantAddress() const
    {
        return restaurantAddress;
    }
};
#endif