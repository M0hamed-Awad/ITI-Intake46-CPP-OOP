#include <iostream>
#include <string>

using namespace std;

void convertDecimalToBinary(int decimalNumber)
{
    if (decimalNumber == 0) return; // Base Case
    convertDecimalToBinary(decimalNumber / 2 /* Quotient */);
    cout << decimalNumber % 2; // Reminder
}

int main()
{
    int decimalNumber;
    cout << "Enter the Decimal Number: ";
    cin >> decimalNumber;
    cout << "\n";

    if (decimalNumber == 0)
        cout << "Binary representation of 0 is 0" << endl;

    else
    {
        cout << "Binary representation of "<< decimalNumber << " is: ";
        convertDecimalToBinary(decimalNumber);
        cout << "\n";
    }

    return 0;
}
