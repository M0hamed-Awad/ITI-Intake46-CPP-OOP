#include <iostream>

using namespace std;

class Stack
{
    int* stackPtr;
    int top;
    int size;
    inline static int count = 0;
    bool isStackEmpty();
    bool isStackFull();

public:
    Stack()
    {
        top = 0;
        size = 10;
        stackPtr = new int [size];
        count++;
    }

    Stack(int size)
    {
        top = 0;
        this -> size = size;
        stackPtr = new int [size];
        count++;
    }

    Stack& push(int element);
    Stack& pop();
    void showElements();
    int getTop();
    int getSize();
    Stack& peek();
    static void showCounter();

    ~Stack()
    {
        delete []stackPtr;
        count--;
    }
};

// ================================================================================ //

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
    cout << "Top Element: " << stackPtr[top - 1] << endl;
    return *this;
}

Stack& Stack::push(int element)
{
    if(isStackFull())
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
    if(isStackEmpty())
    {
        cout << "The stack is Empty!" << endl;
    }
    else
    {
        top --;
    }
    return *this;
}

bool Stack::isStackFull()
{
    return top == size;
}

bool Stack::isStackEmpty()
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

// ====================================================================================== //

int main()
{
    Stack s1;
    Stack s2(5);

    s1.push(10).push(20).push(30).peek();

    s1.showElements();

    s1.pop().showElements();

    s2.push(1).push(2).push(3).push(4).peek().push(5).push(6).peek();

    cout << "Stack s1: ";
    s1.showElements();

    cout << "Stack s2: ";
    s2.showElements();

    Stack::showCounter();

    return 0;
}
