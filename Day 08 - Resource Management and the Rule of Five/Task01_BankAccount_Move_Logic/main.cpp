#include <iostream>
#include <utility>

using namespace std;

class BankAccount
{
    string accountHolder;
    int accountNumber;
    float balance;

    inline static int totalNumberOfAccounts = 0;
    inline static int nextAccountNumber = 1;

    // ----------- Private Functions Declarations ----------- //
    void handleBalanceValidation(float balance);
    bool isBalanceValid(float balance);

public:

    // ----------- Constructors ----------- //

    // -- Default => Disabled --
    BankAccount() = delete;

    // -- Parameterized --
    BankAccount(string accHolder)
        : accountHolder{accHolder},
          accountNumber{nextAccountNumber++},
          balance{0.0}
    {
        totalNumberOfAccounts++;
    }

    // -- Parameterized --
    BankAccount(string accountHolder, float balance);

    // -- Copy --
    BankAccount(const BankAccount& other) = delete;

    // -- Move --
    BankAccount(BankAccount&& other);

    // ----------- Operators ----------- //

    // -- Assignment (Copy) => Disabled --
    BankAccount& operator=(const BankAccount& other) = delete;

    // -- Move Assignment --
    BankAccount& operator=(BankAccount&& other);

    // -- Input / Output --
    friend ostream& operator<<(ostream& os, const BankAccount& c);
    friend istream& operator>>(istream& is, BankAccount& c);

    // ----------- Public Functions Declarations ----------- //
    BankAccount& deposit(float depositAmount);
    BankAccount& withdraw(float withdrawAmount);
    void setAccountHolder(string accountHolder);
    float getBalance();
    static void showTotalNumberOfAccountsCreated();

    // ----------- Destructor ----------- //
    ~BankAccount()
    {
        cout << "\nDestructor called for object with values: " << *this << endl;
        totalNumberOfAccounts--;
    }
};


// ================================== Constructors ================================== //


// -- Parameterized Constructor --
BankAccount::BankAccount(string accountHolder, float balance)
{
    this ->accountHolder = accountHolder;
    handleBalanceValidation(balance);

    accountNumber = nextAccountNumber++;
    totalNumberOfAccounts++;
}

// -- Move Constructor --
BankAccount::BankAccount(BankAccount&& other)  // '&&' -> "rvalue reference" (a temporary object)
{
    this -> accountHolder = move(other.accountHolder);
    this->accountNumber = other.accountNumber;
    this->balance = other.balance;

    other.accountHolder = "Moved Account";
    other.accountNumber = 0;
    other.balance = 0;

    totalNumberOfAccounts++;
    cout << "\nMove Constructor called!" << endl;
}

// =================================== Operators =================================== //


// -- Move Assignment --
BankAccount& BankAccount::operator=(BankAccount&& other) // release the right side
{
    if (this == &other)
    {
        return *this;
    }

    this -> accountHolder = move(other.accountHolder);
    this->accountNumber = other.accountNumber;
    this->balance = other.balance;

    other.accountHolder = "Moved Account";
    other.accountNumber = 0;
    other.balance = 0;

    cout << "\nMove Assignment Operator called!" << endl;
    return *this;
}

// =========== I/O =========== //

// -- Output --
ostream& operator<<(ostream& os, const BankAccount& b)
{
    os << "\nBank Account info:" << endl
       << "Account Holder: " << b.accountHolder << endl
       << "Account Number:" << b.accountNumber << endl
       << "Balance:" << b.balance << endl;

    return os;
}

// -- Input --
istream& operator>>(istream& is, BankAccount& b)
{
    cout << "Enter the Account Holder Name: ";
    // Discard whitespace and "\n"
    is >> ws;
    // Get the Actual Input
    getline(is, b.accountHolder);

    cout << "Enter the Account Balance: ";
    float tempBalance;
    is >> tempBalance;

    // Balance Validation
    b.handleBalanceValidation(tempBalance);
    return is;
}

// ============================== Functions Definitions ============================= //

BankAccount& BankAccount::deposit(float depositAmount)
{
    if (depositAmount < 0)
    {
        cout << "Invalid Deposit Amount!";
    }
    else
    {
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

void BankAccount::setAccountHolder(string accountHolder)
{
    this -> accountHolder = accountHolder;
}

float BankAccount::getBalance()
{
    return balance;
}

void BankAccount::handleBalanceValidation(float balance)
{
    if (isBalanceValid(balance))
    {
        this -> balance = balance;
    }
    else
    {
        cout << "The Balance must be greater than or equal to 0" << endl;
        this -> balance = 0.0;
    }
}

bool BankAccount::isBalanceValid(float balance)
{
    return balance >= 0;
}

void BankAccount::showTotalNumberOfAccountsCreated()
{
    cout << "\nThe Total Number of Bank Accounts Created is: " << totalNumberOfAccounts << endl;
}

// =============================== Main ======================================== //

int main()
{
    // Parameterized Constructor and Counter
    BankAccount acc1("Mohamed Awadallah", 500);
    BankAccount acc2("Sherihan Mohamed");
    BankAccount::showTotalNumberOfAccountsCreated();

    cout << "\n-----------------------------------------------" << endl;

    // Deposit, Withdraw, and Chaining
    acc2.deposit(1000).withdraw(250);
    cout << "\nSherihan's balance: " << acc2.getBalance() << endl;


    cout << "\n-----------------------------------------------" << endl;

    // operator "<<" (show data)
    cout << acc1 << acc2;

    cout << "\n-----------------------------------------------" << endl;

    // Move Constructor (from a temporary)
    BankAccount tempAcc("Temp User", 100);
    BankAccount acc3 = move(BankAccount("Temp User", 100));

    cout << "\nAcc3 Data:" << acc3;

    BankAccount::showTotalNumberOfAccountsCreated();

    cout << "\n-----------------------------------------------" << endl;

    // Move Assignment
    acc1 = move(acc2);
    cout << "\nacc1 (which is now acc2's data): " << acc1;
    cout << "\nacc2 (which is now empty): " << acc2;
    BankAccount::showTotalNumberOfAccountsCreated();

    cout << "\n-----------------------------------------------" << endl;

    // operator ">>" (enter data)
    BankAccount acc4("Will be overwritten");
    BankAccount::showTotalNumberOfAccountsCreated(); //

    cout << "\nEnter new account details for acc4" << endl;
    cin >> acc4;


    cout << "\nYou entered: " << acc4;

    cout << "\n-----------------------------------------------" << endl;

    BankAccount::showTotalNumberOfAccountsCreated();

    cout << "\n--- End of program ---" << endl;

    cout << "\n-----------------------------------------------" << endl;

    return 0;
}
