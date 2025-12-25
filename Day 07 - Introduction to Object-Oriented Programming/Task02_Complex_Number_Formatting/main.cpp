#include <iostream>

using namespace std;

class Complex
{
    float real = 0;
    float imag = 0;

    inline static int count = 0;

public:
    Complex() = default;
//    Complex()
//    {
//        real = 0;
//        imag = 0;
//        count++;
//        cout << "The Default Constructor has been called!" << endl;
//    }

    Complex(float real)
    {
        this -> real = real;
        imag = 0;
        // count++;
        cout << "The Parameterized Constructor has been called!" << endl;
    }

    Complex(float real, float imag)
    {
        this -> real = real;
        this -> imag = imag;
        // count++;
        cout << "The Overloaded Constructor has been called!" << endl;
    }

    void printComplex();
//    static void showCounter();

    ~Complex()
    {
        count--;
        cout << "Destructor called for object with values: ";
        printComplex();
    }
};

// ================================================================================ //

void Complex::printComplex()
{
    if (imag == 0)
        cout << real << endl;
    else if (real == 0)
        if (imag == 1) cout << "i" << endl;
        else if (imag == -1)
            cout << "-i" << endl;
        else
            cout << imag << "i" << endl;
    else if(imag < 0)
        if (imag == -1)
            cout << real << "-i" << endl;
        else
            cout << real << imag << "i" << endl;
    else if (imag == 1)
        cout << real << "+i" << endl;
    else
        cout << real << "+" << imag << "i" << endl;
}

//void Complex::showCounter()
//{
//    cout << "Number of Complex objects created is: " << count << endl;
//}


// ================================================================================ //


int main()
{
//    cout << "\n--- Default Constructor: Both Real & Imaginary = 0 ---\n" << endl;
//    Complex c1; // Not Allowed
//    c1.printComplex();
    // Complex::showCounter();

    cout << "\n\n--- Positive Real & Imaginary ---\n" << endl;
    Complex c2(5, 7);
    c2.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Negative Real & Imaginary ---\n" << endl;
    Complex c3(-3, -3);
    c3.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Only Negative imaginary ---\n" << endl;
    Complex c4(0, -8);
    c4.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Only Positive imaginary ---\n" << endl;
    Complex c5(0, 8);
    c5.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Negative Real & Positive imaginary ---\n" << endl;
    Complex c6(-9, 3);
    c6.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Imaginary = +1 & = -1 ---\n" << endl;
    Complex c7(8, 1);
    Complex c8(8, -1);
    c7.printComplex();
    c8.printComplex();
//    Complex::showCounter();

    cout << "\n\n--- Real only ---\n" << endl;
    Complex c9(5);
    c9.printComplex();
//    Complex::showCounter();


    cout << "\n\n--- imaginary only ---\n" << endl;
    Complex c10(0, -9);
    c10.printComplex();
//    Complex::showCounter();


    cout << "\nEnd of Program\n--------------" << endl;

    return 0;
}
