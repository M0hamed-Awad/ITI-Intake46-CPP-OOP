#include <iostream>
#include <cstdlib>
#include <utility>
#include "Complex.h"

using namespace std;

template <typename T>
class Stack
{
    T* stackPtr;
    int top;
    int size;
    inline static int count = 0;

    // ----------- Private Functions Declarations ----------- //
    bool isEmpty();
    bool isFull();

public:
    // ----------- Constructors ----------- //
    Stack(int size = 5);
    Stack(const Stack& other);
    Stack(Stack&& other);

    // ----------- Operators ----------- //
    Stack& operator=(const Stack& other);
    Stack& operator=(Stack&& other);
    T& operator[](int index);
    // -- Input / Output --
    friend ostream& operator<<(ostream& os, const Stack<T>& s)
    {
        os << "Stack elements: ";
        for (int i = 0; i < s.top; i++)
            os << s.stackPtr[i] << " / ";
        os << endl;
        return os;
    }

    // ----------- Public Functions Declarations ----------- //
    Stack<T>& push(T element);
    Stack& pop();
    T peek();
    int getTop();
    int getSize();
    static void showCounter();

    // ----------- Destructor ----------- //
    ~Stack()
    {
        cout << "\nDestructor is called!\nFor stack with -> " << *this << endl;
        delete []stackPtr;
        count--;
    }
};

// -------------------------- Constructors -------------------------- //

// -- Parameterized Constructor --
template <typename T>
Stack<T>::Stack(int size): size{size}
{
    top = 0;
    stackPtr = new T [size];
    count++;
    cout << "Default Constructor is called!\n" << endl;
}

// -- Copy Constructor --
template <typename T>
Stack<T>::Stack(const Stack& other)
{
    this -> top = other.top;
    this -> size = other.size;
    this -> stackPtr = new T[size]; // Deep Copying, New Address and NOT the same Address

    for(int i=0; i<other.top; i++)
    {
        this -> stackPtr[i] = other.stackPtr[i]; // Deep Copying cont. , copy every value to the New Address
    }

    count++;
    cout << "Copy Constructor called!" << endl;
}

// -- Move Constructor --
template <typename T>
Stack<T>::Stack(Stack&& other)  // '&&' -> "rvalue reference" (a temporary object)
{
    this->stackPtr = other.stackPtr;
    this->top = other.top;
    this->size = other.size;

    other.stackPtr = nullptr;
    other.top = 0;
    other.size = 0;

    count++;
    cout << "Move Constructor called!" << endl;
}

// ============================== Overloading Operators ============================= //

// -- Assignment (Copy) --
template <typename T>
Stack<T>& Stack<T>::operator=(const Stack& other)
{
    // No Self Assignment
    if (this == &other)
    {
        return *this; // Do nothing
    }

    delete[] stackPtr;

    this->size = other.size;
    this->top = other.top;
    this->stackPtr = new T[size];

    for (int i = 0; i < top; i++)
        this->stackPtr[i] = other.stackPtr[i];

    cout << "Copy Assignment Operator called!" << endl;
    return *this;
}

// -- Move Assignment --
template <typename T>
Stack<T>& Stack<T>::operator=(Stack&& other) // release the right side
{
    // No Self Assignment
    if (this == &other)
    {
        return *this;
    }

    delete[] stackPtr;

    this->stackPtr = other.stackPtr;
    this->top = other.top;
    this->size = other.size;

    other.stackPtr = nullptr;
    other.top = 0;
    other.size = 0;

    cout << "Move Assignment Operator called!" << endl;
    return *this;
}

// -- "[]" operator --
template <typename T>
T& Stack<T>::operator[](int index)
{
    if (index < 0 || index >= top) // or size
    {
        cout << "Index out of range!" << endl;
        exit(1);
    }
    return stackPtr[index];
}

// ============================== Functions Definitions ============================= //

template <typename T>
int Stack<T>::getTop()
{
    return top;
}

template <typename T>
int Stack<T>::getSize()
{
    return size;
}

template <typename T>
Stack<T>& Stack<T>::push(T element)
{
    if(isFull())
    {
        cout << "The stack is Full! The element is Ignored." << endl;
    }
    else
    {
        stackPtr[top] = element;
        top ++;
    }
    return *this;
}

template <typename T>
Stack<T>& Stack<T>::pop()
{
    if(isEmpty())
    {
        cout << "The stack is Empty!" << endl;
    }
    else
    {
        top --;
    }
    return *this;
}

template <typename T>
T Stack<T>::peek()
{
    if (isEmpty())
    {
        cout << "Stack is empty! Returning default value." << endl;
        return T(); // Returns the default for T (0 for int, "" for string)
    }
    return stackPtr[top - 1];
}

template <typename T>
bool Stack<T>::isFull()
{
    return top == size;
}

template <typename T>
bool Stack<T>::isEmpty()
{
    return top == 0;
}

template <typename T>
void Stack<T>::showCounter()
{
    cout << "Number of Stack objects created is: " << count << endl;
}

// =============================== Main ======================================== //

int main()
{
    // --- Different types of Stacks ---
    Stack<int> intStack;
    Stack<char> charStack(20);
    Stack<string> stringStack(4);

    // *** Stack<int> *** //
    intStack.push(10).push(20).push(30);
    cout << "Before Pop: " << intStack;
    cout << "Top element is: " << intStack.peek() << endl;
    intStack.pop();
    cout << "After Pop: " << intStack;
    cout << intStack;
    cout << "For the Stack<int> ==> ";
    Stack<int>::showCounter();

    cout << "\n\n=============================================================================\n\n";

    // *** Stack<char> *** //
    charStack.push('M').push('O').push('H').push('A').push('M').push('E').push('D');
    cout << "Top element is: " << charStack.peek() << endl;
    cout << charStack;
    cout << "For the Stack<char> ==> ";
    Stack<int>::showCounter();

    cout << "\n\n=============================================================================\n\n";

    // *** Stack<string> *** //
    stringStack.push("Mohamed").push("Awadallah").push("Serry").push("Ahmed");
    cout << "Before Pop: " << stringStack;
    cout << "Top element is: " << stringStack.peek() << endl;
    stringStack.pop();
    cout << "After Pop: " << stringStack;
    cout << "For the Stack<string> ==> ";
    Stack<int>::showCounter();

    cout << "\n\n=============================================================================\n\n";

    // *** Stack<Complex> *** //
    Stack<Complex> complexStack(5);

    Complex c1(1, 2);  // 1 + 2i
    Complex c2(5, -3); // 5 - 3i

    complexStack.push(c1);
    complexStack.push(c2);
    complexStack.push(Complex(0, -1)); // Push a temporary "-i"

    cout << "\nComplex Stack contents: " << complexStack;
    cout << "Before Pop: " << complexStack;
    cout << "Top element is: " << complexStack.peek() << endl; // -i
    complexStack.pop();
    cout << "\nAfter pop: " << complexStack;
    cout << "For the Stack<Complex> ==> ";
    Stack<Complex>::showCounter(); // 1

    cout << "\n\n============================= Program End Here! ================================\n\n";
    return 0;
}
