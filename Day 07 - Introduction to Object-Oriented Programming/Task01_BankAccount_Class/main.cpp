#include <iostream>

using namespace std;

class BankAccount
{
    string accountHolder;
    int accountNumber;
    float balance;

    inline static int totalNumberOfAccounts = 0;
    inline static int nextAccountNumber = 1;

public:
    BankAccount()
    {
        accountHolder = "Unknown User";
        balance = 0.0;
        accountNumber = nextAccountNumber++;
        totalNumberOfAccounts++;
    }

    BankAccount(string accountHolder)
    {
        this ->accountHolder = accountHolder;
        balance = 0.0;
        accountNumber = nextAccountNumber++;
        totalNumberOfAccounts++;
    }

    BankAccount(string accountHolder, float balance)
    {
        this ->accountHolder = accountHolder;
        if (balance >= 0)
        {
            this -> balance = balance;
        }
        else
        {
            cout << "The Balance must be greater than or equal to 0" << endl;
            this -> balance = 0.0;
        }

        accountNumber = nextAccountNumber++;
        totalNumberOfAccounts++;
    }

    BankAccount& deposit(float depositAmount);
    BankAccount& withdraw(float withdrawAmount);
    void setAccountHolder(string accountHolder);
    void showAccount();
    float getBalance();
    static void showTotalNumberOfActiveAccounts();

    ~BankAccount()
    {
        totalNumberOfAccounts--;
    }
};


// ================================================================================ //


BankAccount& BankAccount::deposit(float depositAmount)
{
    if (depositAmount < 0){
        cout << "Invalid Deposit Amount!";
    }
    else {
        balance = balance + depositAmount;
    }
    return *this;
}

BankAccount& BankAccount::withdraw(float withdrawAmount)
{
    if (withdrawAmount > balance)
        cout << "Insufficient balance!" << endl;
    else
        balance -= withdrawAmount;
    return *this;
}

void BankAccount::setAccountHolder(string accountHolder){
    this -> accountHolder = accountHolder;
}

void BankAccount::showAccount()
{
    cout << "\nBank Account info:" << endl;
    cout << "Account Holder: " << accountHolder << endl;
    cout << "Account Number:" << accountNumber << endl;
    cout << "Balance:" << balance << endl;
}

float BankAccount::getBalance()
{
    return balance;
}

void BankAccount::showTotalNumberOfActiveAccounts()
{
    cout << "\nNumber of Active Bank Accounts is: " << totalNumberOfAccounts << endl;
}

// ================================================================================ //

int main()
{
    BankAccount acc1("Ahmed");
    BankAccount acc2("Sara", 5000);
    BankAccount acc3;
    acc3.setAccountHolder("Mohamed");

    acc1.deposit(1000).withdraw(200).showAccount();
    acc2.deposit(2000).withdraw(6000).showAccount();
    acc3.deposit(3000).withdraw(500).showAccount();

    BankAccount::showTotalNumberOfActiveAccounts();

    return 0;
}
