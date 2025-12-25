#include <iostream>

using namespace std;

int main()
{
    int score;

    cout << "Enter your score (from 0 to 100): ";
    cin >> score;

    if (score >= 85 && score <= 100)
        cout << "Your grade is: A" << endl;
    else if (score >= 75 && score <= 84)
        cout << "Your grade is: B" << endl;
    else if (score >= 65 && score <= 74)
        cout << "Your grade is: C" << endl;
    else if (score >= 60 && score <= 64)
        cout << "Your grade is: D" << endl;
    else if (score < 60)
        cout << "Your grade is: F" << endl;
    else
        cout << "Invalid score!" << endl;
    return 0;
}
