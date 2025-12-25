#include <iostream>

using namespace std;

void swapNumbers(int &firstNum, int &secondNum){
    int temp = firstNum;
    firstNum = secondNum;
    secondNum = temp;
}

int main()
{
    int num1 = 88, num2 = 44;

    cout << "The numbers BEFORE swapping,\tFirst Number: " << num1 << ", Second Number: " << num2 << ".\n" << endl;

    swapNumbers(num1, num2);

    cout << "The numbers AFTER swapping,\tFirst Number: " << num1 << ", Second Number: " << num2 << ".\n" << endl;
    return 0;
}
