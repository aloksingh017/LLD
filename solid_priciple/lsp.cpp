#include <iostream>
#include <vector>
#include <typeinfo>
#include <stdexcept>

using namespace std;

class DepositOnlyAccount
{
public:
    virtual void deposit(double amount) = 0;
};

class withdrawableAccount : public DepositOnlyAccount
{
public:
    virtual void withdraw(double amount) = 0;
};

class savingAccount : public withdrawableAccount
{
private:
    double balance;

public:
    savingAccount()
    {
        balance = 0;
    }
    void deposit(double amount)
    {
        balance += amount;
        cout << "Deposited: " << amount << ", New Balance: " << balance << endl;
    }
    void withdraw(double amount)
    {
        if (balance >= amount)
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << ", New Balance: " << balance << endl;
        }
        else
        {
            cout << "Insufficient balance to withdraw " << amount << endl;
        }
    }
};

class currentAccount : public withdrawableAccount
{
private:
    double balance;

public:
    currentAccount()
    {
        balance = 0;
    }
    void deposit(double amount)
    {
        balance += amount;
        cout << "Deposited: " << amount << ", New Balance: " << balance << endl;
    }
    void withdraw(double amount)
    {
        if (balance >= amount)
        {
            balance -= amount;
            cout << "Withdrawn: " << amount << ", New Balance: " << balance << endl;
        }
        else
        {
            cout << "Insufficient balance to withdraw " << amount << endl;
        }
    }
};

class FixedTermAccount : public DepositOnlyAccount
{
private:
    double balance = 0;

public:
    FixedTermAccount()
    {
        balance = 0;
    }
    void deposit(double amount)
    {
        balance += amount;
        cout << "Deposited: " << amount << ", New Balance: " << balance << endl;
    }
};

class BankClient
{
private:
    vector<withdrawableAccount *> withdrawbaleAccounts;
    vector<DepositOnlyAccount *> depositOnlyAccounts;

public:
    BankClient(vector<withdrawableAccount *> withdrawableAccounts, vector<DepositOnlyAccount *> depositOnlyAccounts)
    {
        this->withdrawbaleAccounts = withdrawableAccounts;
        this->depositOnlyAccounts = depositOnlyAccounts;
    }

    void processTransactions()
    {
        for (auto acc : withdrawbaleAccounts)
        {
            acc->deposit(1000);
            acc->withdraw(500);
        }

        for (auto acc : depositOnlyAccounts)
        {
            acc->deposit(2000);
            // acc->withdraw(500); // This line would cause a compile-time error
        }
    }
};

int main()
{
    vector<withdrawableAccount *> withdrawableAccounts;
    withdrawableAccounts.push_back(new savingAccount());
    withdrawableAccounts.push_back(new currentAccount());

    vector<DepositOnlyAccount *> depositOnlyAccounts;
    depositOnlyAccounts.push_back(new FixedTermAccount());

    BankClient *client = new BankClient(withdrawableAccounts, depositOnlyAccounts);
    client->processTransactions();

    return 0;
}