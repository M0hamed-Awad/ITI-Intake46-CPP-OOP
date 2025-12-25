#include "Complex.h"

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


