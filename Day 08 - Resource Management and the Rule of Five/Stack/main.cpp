#include <iostream>
#include <cstdlib>
#include <utility>

using namespace std;

class Stack
{
    int* stackPtr;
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
    int& operator[](int index);
    // -- Input / Output --
    friend ostream& operator<<(ostream& os, const Stack& s);

    // ----------- Public Functions Declarations ----------- //
    Stack& push(int element);
    Stack& pop();
    Stack& peek();
    void showElements();
    int getTop();
    int getSize();
    static void showCounter();

    // ----------- Destructor ----------- //
    ~Stack()
    {
        delete []stackPtr;
        count--;
        cout << "Destructor is called!" << endl;
    }
};

// -------------------------- Constructors -------------------------- //

// -- Parameterized Constructor --
Stack::Stack(int size): size{size}
{
    top = 0;
    stackPtr = new int [size];
    count++;
    cout << "Default Constructor is called!" << endl;
}

// -- Copy Constructor --
Stack::Stack(const Stack& other)
{
    this -> top = other.top;
    this -> size = other.size;
    this -> stackPtr = new int[size]; // Deep Copying, New Address and NOT the same Address

    for(int i=0; i<other.top; i++)
    {
        this -> stackPtr[i] = other.stackPtr[i]; // Deep Copying cont. , copy every value to the New Address
    }

    count++;
    cout << "Copy Constructor called!" << endl;
}

// -- Move Constructor --
Stack::Stack(Stack&& other)  // '&&' -> "rvalue reference" (a temporary object)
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
Stack& Stack::operator=(const Stack& other)
{
    // No Self Assignment
    if (this == &other)
    {
        return *this; // Do nothing
    }

    delete[] stackPtr;

    this->size = other.size;
    this->top = other.top;
    this->stackPtr = new int[size];

    for (int i = 0; i < top; i++)
        this->stackPtr[i] = other.stackPtr[i];

    cout << "Copy Assignment Operator called!" << endl;
    return *this;
}

// -- Move Assignment --
Stack& Stack::operator=(Stack&& other) // release the right side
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
int& Stack::operator[](int index)
{
    if (index < 0 || index >= top) // or size
    {
        cout << "Index out of range!" << endl;
        exit(1);
    }
    return stackPtr[index];
}

// ============================== Functions Definitions ============================= //

int Stack::getTop()
{
    return top;
}

int Stack::getSize()
{
    return size;
}

Stack& Stack::peek()
{
    if (!(isEmpty()))
        cout << "Top Element: " << stackPtr[top - 1] << endl;
    return *this;
}

Stack& Stack::push(int element)
{
    if(isFull())
    {
        cout << "The stack is Full!\nThe element ( " << element << " ) is Ignored." << endl;
    }
    else
    {
        stackPtr[top] = element;
        top ++;
    }
    return *this;
}

Stack& Stack::pop()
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

bool Stack::isFull()
{
    return top == size;
}

bool Stack::isEmpty()
{
    return top == 0;
}

void Stack::showElements()
{
    cout << "Stack elements: ";
    for (int i = 0; i < top; i++)
        cout << stackPtr[i] << " ";
    cout << endl;
}

void Stack::showCounter()
{
    cout << "Number of Stack objects created is: " << count << endl;
}

// =============================== Main ======================================== //

int main()
{
    // --- Default & Parameterized Constructors with (size = 5) & Chaining & Counter ---
    Stack s1;
    Stack s2(3);
    s1.push(10).push(20).push(30);
    s1.showElements();
    Stack::showCounter(); // 2

    cout << "\n===================================================\n" << endl;
    // --- isFull() & pop() ---
    s1.push(40).push(50);
    s1.showElements();
    s1.push(60); // The stack is Full!
    s1.pop().peek(); // pop 50, show 40
    s1.showElements(); // 10 20 30 40

    cout << "\n===================================================\n" << endl;
    // --- Copy Constructor ---
    Stack s3(s1); // <===
    Stack::showCounter(); // 3 (new object created)
    s1.pop(); // pop 40
    cout << "s1 (original after pop): ";
    s1.showElements(); // 10 20 30
    cout << "s3 (copy): ";
    s3.showElements(); // 10 20 30 40 (deep copy, separate objects places in memory)

    cout << "\n===================================================\n" << endl;
    // --- Copy Assignment ---
    s2 = s3; // <===
    Stack::showCounter(); // 3 (no new object)
    cout << "s2 (now a copy of s3): ";
    s2.showElements(); // 10 20 30 40

    cout << "\n===================================================\n" << endl;
    // --- Move Constructor ---
    Stack s4 = move(s3); // <===
    Stack::showCounter(); // 4 (new object created)
    cout << "s4 (moved from s3): ";
    s4.showElements(); // 10 20 30 40
    cout << "s3 (moved-from): ";
    s3.showElements(); // (empty)
    s3.push(1); // The stack is Full!
    // No Crash Because we check if the Stack is Full or not first
    // Crash only if we try (s3.stackPtr) directly without checking if the stack full or not,
    // as the "stackPtr" is "nullptr"

    cout << "\n===================================================\n" << endl;
    // --- Move Assignment ---
    s2 = std::move(s4); // <===
    Stack::showCounter(); // 4 (no new object)
    cout << "s2 (moved from s4): ";
    s2.showElements(); // 10 20 30 40
    cout << "s4 (moved-from): ";
    s4.showElements(); // (empty)

    cout << "\n===================================================\n" << endl;
    // --- operator "[]" ---
    cout << "s2[1] (read): " << s2[1] << endl; // 20
    s2[1] = 999; // Access & Modify
    cout << "s2[1] (after write): " << s2[1] << endl; // 999
    s2.showElements(); // 10 999 30 40

    cout << "\n===================================================\n" << endl;
    // --- operator "[]" (Out of Bounds) ---
    cout << "Attempting to access s2[99]..." << endl;
    s2[99]; // Will cause the program to "exit(1)" and stop.
    cout << "This line will not be printed." << endl;

    return 0;
}
