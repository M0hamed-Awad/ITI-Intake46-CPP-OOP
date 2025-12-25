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

// =============================== Overloading Operators ============================ //

// ----------------------- Arithmetic ----------------------- //

// ( "+" )
Complex Complex::operator+(const Complex& other)
{
    Complex result;
    result.real = other.real + real;
    result.imag = other.imag + imag;
    return result;
}

// ( "-" )
Complex Complex::operator-(const Complex& other)
{
    Complex result;
    result.real = this->real - other.real;
    result.imag = this->imag - other.imag;
    return result;
}

// ( "/" )
Complex Complex::operator/(const Complex& other)
{
    // Formula: (a+bi) / (c+di) = ( (ac+bd) / (c^2+d^2) ) + ( (bc-ad) / (c^2+d^2) )i

    // 'this' = (a + bi) & 'other' = (c + di)
    // a = this->real,  b = this->imag
    // c = other.real,  d = other.imag

    // Calculate the denominator (c^2 + d^2)
    float denominator = (other.real * other.real) + (other.imag * other.imag);

    // Avoid dividing by Zero
    if (denominator == 0)
    {
        cout << "Error: Division by zero!" << endl;
        return Complex(0, 0);
    }

    Complex result;

    // Calculate the new real part: (ac + bd) / (c^2 + d^2)
    result.real = ( (this->real * other.real) + (this->imag * other.imag) ) / denominator;

    // Calculate the new imaginary part: (bc - ad) / (c^2 + d^2)
    result.imag = ( (this->imag * other.real) - (this->real * other.imag) ) / denominator;
    return result;
}

// ( "*" )
Complex Complex::operator*(const Complex& other)
{
    // Formula: (a+bi) * (c+di) = (ac - bd) + (ad + bc)i
    // 'this' = (a + bi) & 'other' = (c + di)
    // a = this->real,  b = this->imag
    // c = other.real,  d = other.imag

    Complex result;

    // Calculate the new real part: (ac - bd)
    result.real = (this->real * other.real) - (this->imag * other.imag);

    // Calculate the new real part: (ad + bc)
    result.imag = (this->real * other.imag) + (this->imag * other.real);
    return result;
}

// ----------------------- Comparison ----------------------- //

// =========== Equality =========== //
// ( "==" )
bool Complex::operator==(const Complex& other)
{
    return (real == other.real) && (imag == other.imag);
}

// ( "!=" )
bool Complex::operator!=(const Complex& other)
{
    return !(*this == other); // = !( (real == other.real) && (imag == other.imag) )
}

// =========== Relational =========== //
// ( "<" )
bool Complex::operator<(const Complex& other)
{
    float otherMagnitude = sqrt(other.real * other.real + other.imag * other.imag);
    float magnitude = sqrt(real * real + imag * imag);

    return magnitude /*Caller*/ < otherMagnitude; /*Compared to Value*/
}

// ( "<=" )
bool Complex::operator<=(const Complex& other)
{
    float otherMagnitude = sqrt(other.real * other.real + other.imag * other.imag);
    float magnitude = sqrt(real * real + imag * imag);

    return magnitude /*Caller*/ <= otherMagnitude; /*Compared to Value*/
}


// ( ">" )
bool Complex::operator>(const Complex& other)
{
    float otherMagnitude = sqrt(other.real * other.real + other.imag * other.imag);
    float magnitude = sqrt(real * real + imag * imag);

    return magnitude /*Caller*/ > otherMagnitude; /*Compared to Value*/
}

// ( ">=" )
bool Complex::operator>=(const Complex& other)
{
    float otherMagnitude = sqrt(other.real * other.real + other.imag * other.imag);
    float magnitude = sqrt(real * real + imag * imag);

    return magnitude /*Caller*/ >= otherMagnitude; /*Compared to Value*/
}

// =========== Increment ( "++" ) =========== //
// ( "Prefix" )
Complex& Complex::operator++()
{
    real++;
    imag++;
    return *this;
}

// ( "Postfix" )
Complex Complex::operator++(int)
{
    Complex temp = *this;
    ++(*this);
    return temp;
}

// =========== Decrement ( "--" ) =========== //
// ( "Prefix" )
Complex& Complex::operator--()
{
    real--;
    imag--;
    return *this;
}

// ( "Postfix" )
Complex Complex::operator--(int)
{
    Complex temp = *this;
    --(*this);
    return temp;
}

// =========== Type Casting =========== //

Complex::operator float()
{
    return sqrt(real * real + imag * imag); // magnitude
}

// =========== I/O =========== //
// -- Output --
ostream& operator<<(ostream& os, const Complex& c)
{
    if (c.imag == 0 && c.real == 0)
        os << 0;
    else if (c.imag != 0 && c.real != 0)
    {
        if (c.imag > 0)
            (c.imag == 1) ?   os << c.real << " + i"
                                 : os << c.real << " + " << c.imag << "i";
        else
            (c.imag == -1) ?   os << c.real << " - i"
                                  : os << c.real << " - " << abs(c.imag)<< "i";
    }
    else if (c.real == 0)
    {
        if (c.imag == 1) os << "i";
        else if (c.imag == -1) os << "-i";
        else os << c.imag << "i";
    }
    else if (c.imag == 0)
        os << c.real;

    return os;
}

// -- Input --
istream& operator>>(istream& is, Complex& c)
{
    cout << "Enter real part: ";
    is >> c.real;

    cout << "Enter imaginary part: ";
    is >> c.imag;
    return is;
}


// =============================== Main ======================================== //


int main()
{
    // ----------------------------- Constructors -----------------------------
    Complex c0{0, 0};
    Complex c1{3, 4};
    Complex c2{5, -12};
    Complex c3;
    Complex c4{8};
    Complex c5{3, 4};

    cout << "c1: " << c1 << endl; // 3 + 4i
    cout << "c2: " << c2 << endl; // 5 - 12i
    cout << "c3 (default): " << c3 << endl; // 0
    cout << "c4 (one parameter): " << c4 << endl; // 8

    // ----------------------------- I/O -----------------------------
    cout << "\n=====================================================================\n";
    cout << "\nEnter a new complex number for c3:" << endl;
    cin >> c3; // -7 , 15
    cout << "You entered: " << c3 << endl;

    // ----------------------------- Formatting Tests -----------------------------
    cout << "\n=====================================================================\n";
    cout << "\nTest (real = 0, imaginary = 1): " << Complex(0, 1) << endl;
    cout << "\nTest (real = 0, imaginary = -1): " << Complex(0, -1) << endl;
    cout << "\nTest (real = 5, imaginary = 1): " << Complex(5, 1) << endl;
    cout << "\nTest (real = 5, imaginary = -1): " << Complex(5, -1) << endl;
    cout << "\nTest (real = 0, imaginary = 8): " << Complex(0, 8) << endl;
    cout << "\nTest (real = 0, imaginary = -8): " << Complex(0, -8) << endl;

    // ----------------------------- Arithmetic Operations -----------------------------
    cout << "\n=====================================================================\n";
    cout << "\n( " << c1 << " )" << " + " << "( " << c2 << " )" << " = " << (c1 + c2) << endl; // 8 - 8i
    cout << "\n( " << c1 << " )" << " - " << "( " << c2 << " )" << " = " << (c1 - c2) << endl; // -2 + 16i
    cout << "\n( " << c1 << " )" << " * " << "( " << c2 << " )" << " = " << (c1 * c2) << endl; // 63 - 16i
    cout << "\n( " << c1 << " )" << " / " << "( " << c2 << " )" << " = " << (c1 / c2) << endl; // -0.195... - 0.331...i
    cout << "\n( " << c1 << " )" << " / " << "( " << c0 << " )" << " = " << (c1 / c0) << endl; // Test division by zero

    // ----------------------------- Relational Operations -----------------------------
    cout << "\n=====================================================================\n\n";
    cout << c1 << " (mag 5) < " << c2 << " (mag 13): " << boolalpha << (c1 < c2) << endl; // true
    cout << c1 << " (mag 5) > " << c2 << " (mag 13): " << boolalpha << (c1 > c2) << endl; // false
    cout << c1 << " == " << c5 << ": " << boolalpha << (c1 == c5) << endl; // true
    cout << c1 << " != " << c2 << ": " << boolalpha << (c1 != c2) << endl; // true

    // -----------------------------  Increment/Decrement -----------------------------
    cout << "\n=====================================================================\n\n";
    cout << "c4 starts as: " << c4 << endl; // 8
    cout << "Prefix ++c4: " << ++c4 << endl; // 9 + i
    cout << "c4 is now: " << c4 << endl;   // 9 + i
    cout << "Postfix c4++: " << c4++ << endl; // 9 + i (prints old value)
    cout << "\nc4 is now: " << c4 << endl;   // 10 + 2i
    cout << "Prefix --c4: " << --c4 << endl; // 9 + i
    cout << "Postfix c4--: " << c4-- << endl; // 9 + i (prints old value)
    cout << "\nc4 ends as: " << c4 << endl;   // 8

    // -----------------------------  Type Casting -----------------------------
    cout << "\n=====================================================================\n\n";
    float magnitude = c1; // = (float)c1
    cout << "Magnitude of ( " << c1 << " ) is " << magnitude << endl; // 5

    cout << "\n--- End of program ---" << endl;
    return 0;
}
