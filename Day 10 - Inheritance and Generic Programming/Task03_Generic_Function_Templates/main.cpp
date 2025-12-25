#include <iostream>
#include "Complex.h"

using namespace std;

template <typename T>
T sum(T x, T y)
{
    return x + y;
}


int main()
{
    //--- int ---
    cout << 10 << " + " << 20 << " = " << sum(10, 20) << endl; // 30
    cout << "\n";

    // --- float ---
    cout << 5.5f << " + " << 2.1f << " = " << sum(5.5f, 2.1f) << endl; // 7.6
    cout << "\n";

    // --- double ---
    cout << 100.25 << " + " << 200.5 << " = " << sum(100.25, 200.5) << endl; // 300.75
    cout << "\n";

    // ---  Complex ---
    Complex c1(3, 4);  // 3 + 4i
    Complex c2(5, 2);  // 5 + 2i
    cout << "(" << c1 << ") + (" << c2 << ") = " << sum(c1, c2) << endl; // 8 + 6i
    cout << "\n";

    // --- string ---
    string s1 = "Hello, ";
    string s2 = "World!";
    cout << "\"" << s1 << "\" + \"" << s2 << "\" = \"" << sum(s1, s2) << "\"" << endl; // "Hello, World!"
    cout << "\n";

    return 0;
}
