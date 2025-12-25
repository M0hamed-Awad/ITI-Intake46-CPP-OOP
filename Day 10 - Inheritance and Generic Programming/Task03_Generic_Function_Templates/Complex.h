#ifndef COMPLEX_H_INCLUDED
#define COMPLEX_H_INCLUDED



#endif // COMPLEX_H_INCLUDED


#pragma once // Header guard

#include <iostream>
#include <math.h>

using namespace std;

class Complex
{
    float real{0};
    float imag{0};

public:
    // ----------- Constructors ----------- //
    Complex() = default;
    Complex(float r, float i): real(r), imag(i) {}
    Complex(float r): real(r), imag(0) {}

    // ----------- Operators ----------- //
    // -- Arithmetic --
    Complex operator+(const Complex& other);
    Complex operator-(const Complex& other);
    Complex operator/(const Complex& other);
    Complex operator*(const Complex& other);

    // -- Relational --
    bool operator==(const Complex& other);
    bool operator!=(const Complex& other);
    bool operator>(const Complex& other);
    bool operator>=(const Complex& other);
    bool operator<(const Complex& other);
    bool operator<=(const Complex& other);

    // -- Increment --
    // ( "Prefix" )
    Complex& operator++();
    // ( "Postfix" )
    Complex operator++(int);

    // -- Decrement --
    // ( "Prefix" )
    Complex& operator--();
    // ( "Postfix" )
    Complex operator--(int);

    // -- Type Casting --
    operator float();

    // -- Input / Output --
    friend ostream& operator<<(ostream& os, const Complex& c);
    friend istream& operator>>(istream& is, Complex& c);

    // ----------- Public Functions Declarations ----------- //
    static void showCounter();

    // ----------- Destructor ----------- //
    ~Complex()
    {
        cout << "Destructor called for object with values: " << *this << endl;
    }
};
