#include <iostream>

using namespace std;

int main()
{
    double num1, num2;
    char choice;

    while (true)
    {
        cout << "Enter the 1st number: ";
        cin >> num1;
        cout << "Enter the 2nd number: ";
        cin >> num2;

        cout << "Please enter your choice: " << endl;
        cout << "a -> Add" << endl;
        cout << "b -> Subtract" << endl;
        cout << "c -> Multiply" << endl;
        cout << "d -> Divide" << endl;
        cout << "e -> Exit \n" << endl;
        cin >> choice;
        cout << endl;

        switch (choice)
        {
        case 'a':
        case 'A':
            cout << "Result: " << num1 + num2 << "\n\n";
            break;

        case 'b':
        case 'B':
            cout << "Result: " << num1 - num2 << "\n\n";
            break;

        case 'c':
        case 'C':
            cout << "Result: " << num1 * num2 << "\n\n";
            break;

        case 'd':
        case 'D':
            if (num2 != 0)
                cout << "Result: " << num1 / num2 << "\n\n";
            else
                cout << "Error: Cannot divide by zero!" << "\n\n";
            break;

        case 'e':
        case 'E':
            cout << "Exiting..." << endl;
            return 0;

        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
    }

    return 0;
}
