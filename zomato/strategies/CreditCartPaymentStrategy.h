#ifndef CREDIT_CART_PAYMENT_STRATEGY_H
#define CREDIT_CART_PAYMENT_STRATEGY_H

#include "PaymentStrategy.h"

class CreditCardPaymentStrategy : public PaymentStrategy
{
private:
    string cardNumber;

public:
    CreditCardPaymentStrategy(const string &card)
    {
        cardNumber = card;
    }
    void pay(double amount) override
    {
        cout << "Processing credit card payment of ₹" << amount << " using card number: " << cardNumber << endl;
    }
};
#endif // CREDIT_CART_PAYMENT_STRATEGY_H