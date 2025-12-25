#include <iostream>

using namespace std;

void swapNumbersByAddress(int* firstNumPtr, int* secondNumPtr){
    int temp = *firstNumPtr;
    *firstNumPtr = *secondNumPtr;
    *secondNumPtr = temp;
}

void swapNumbersByReference(int &firstNum, int &secondNum){
    int temp = firstNum;
    firstNum = secondNum;
    secondNum = temp;
}

int main()
{
    int num1 = 5, num2 = 9;
    cout << "The numbers before swapping  are (" << num1 << ", " << num2 << ").\n\n" << endl;

    // By Reference
    swapNumbersByReference(num1, num2);
    cout << "The numbers after swapping by reference are (" << num1 << ", " << num2 << ")." << endl;

    // By Address
    swapNumbersByAddress(&num1, &num2);
    cout << "The numbers after swapping by address are (" << num1 << ", " << num2 << ")." << endl;

    return 0;
}
