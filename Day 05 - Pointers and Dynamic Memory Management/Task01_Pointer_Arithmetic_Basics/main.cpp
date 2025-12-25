#include <iostream>

using namespace std;

const int ARRAY_SIZE = 3;

int main()
{
    int arr[ARRAY_SIZE];
    int *pArr = arr;

    for(int i = 0; i < ARRAY_SIZE; i++)
    {
        cout << "Enter the element number ( " << i+1 << " ): ";
        cin >> *pArr;
        pArr++;
    }

    cout << "\n" << endl;

    for(int i = 0; i < ARRAY_SIZE; i++)
    {
        cout << "Element number ( " << i+1 << " ) is: " << *(arr+i) << endl;
    }


    return 0;
}
