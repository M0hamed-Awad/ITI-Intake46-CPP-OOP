#include <iostream>

using namespace std;

int fibonacci(int n)
{
    return  (n == 1 || n== 0)?  n :  fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int testNumber;

    cout << "Enter the Fibonacci number: ";
    cin >> testNumber;
    cout << "\n";

    cout << "The Fibonacci Series for the number ( " << testNumber << " ) is: " << endl;
    for (int i = 0; i < testNumber; i++)
    {
        cout << fibonacci(i) << " ";
    }

    cout << "\n\n";
    return 0;
}
