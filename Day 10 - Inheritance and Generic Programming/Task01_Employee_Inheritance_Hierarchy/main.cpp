#include <iostream>
#include <string>

using namespace std;

// Base Class
class Employee
{
protected:
    string name;
    int id;
    double salary;

public:
    // Base Class Constructor
    Employee(string n, int i, double s) : name(n), id(i), salary(s)
    {
        cout << "\n-> Employee Constructor called for: " << name << endl;
    }

    void doWork()
    {
        cout << "\n" << name << " is performing general employee duties." << endl;
    }

    // A common method
    void showDetails()
    {
        cout << "Name: " << name << ",\nID: " << id << ",\nSalary: $" << salary << endl;
    }

        // Base Class Destructor
    ~Employee()
    {
        cout << "-> Employee Destructor called for: " << name << endl;
    }
};

// Derived Class
// "Manager is-a Employee"
class Manager : public Employee
{
private:
    double managementBonus;

public:
    // Derived constructor calls the Base constructor
    Manager(string n, int i, double s, double b)
        : Employee(n, i, s), managementBonus(b)
    {
        cout << "-> Manager Constructor called for: " << name << endl;
    }

    // "Method Hiding"
    void showDetails()
    {
        // Call the Base class version first
        Employee::showDetails();
        // Add the new, specialized behavior
        cout << "Bonus: $" << managementBonus << endl;
    }

    // Adding a new method specific to Manager
    void approveTimeOff()
    {
        cout << name << " is doing some Management Work." << endl;
    }

    ~Manager()
    {
        cout << "-> Manager Destructor called for: " << name << endl;
    }

};

// A Second Derived Class
class Developer : public Employee
{
private:
    string programmingLanguage;

public:
    Developer(string n, int i, double s, string lang)
        : Employee(n, i, s), programmingLanguage(lang)
    {
        cout << "-> Developer Constructor called for: " << name << endl;
    }

    ~Developer()
    {
        cout << "-> Developer Destructor called for: " << name << endl;
    }

    // Overriding the method with a "Developer" version
    void showDetails()
    {
        // Call the Base class version first
        Employee::showDetails();
        // Add the new, specialized behavior
        cout << "-> Language: " << programmingLanguage << endl;
    }

    // New method specific to Developer
    void writeCode()
    {
        cout << name << " is writing code in " << programmingLanguage << "." << endl;
    }
};

// Main Function to Test the Concepts
int main()
{
    // --- Creating a Employee ---
    Employee emp("Mohamed", 105, 899898);

    // --- Employee's Actions ---
    // All From Employee
    emp.doWork();
    emp.showDetails();

    // --- Creating a Manager ---
    cout << "\n\n======================================================================\n\n";
    Manager mgr("Ahmed", 101, 90000, 15000);

    // --- Manager's Actions ---
    mgr.doWork();       // From Employee
    mgr.showDetails();  // OVERRIDDEN => From Manager
    mgr.approveTimeOff(); // NEW method from Manager

    cout << "\n\n======================================================================\n\n";

    // --- Creating a Developer ---
    Developer dev("Ali", 202, 80000, "C++");

    // --- Developer's Actions ---
    dev.doWork();
    dev.showDetails();  // OVERRIDDEN => From Developer
    dev.writeCode();    // NEW method from Developer

    cout << "\n\n========================= End of Program =============================\n\n";
    return 0;
}
