#include <iostream>
#include <span>
#include <array>

using namespace std;

void printSpan(span<int> nums)
{
    for (int n : nums)
        cout << n << " ";
    cout << "\n";
}

span<int> replaceHalvesWith0sAnd1s(span<int> numbers)
{
    int middle = numbers.size() / 2;

    span<int> firstHalf = numbers.first(middle);
    span<int> secondHalf = numbers.last(numbers.size() - middle);

    // First half, the 0s
    for (int& n : firstHalf) n = 0;
    // Second half, the 1s
    for (int& n : secondHalf) n = 1;

//    for (int i = 0; i < numbers.size(); i++){
//        (i < middle) ? numbers[i] = 0 : numbers[i] = 1;
//    }

    return numbers;
}

int main()
{
    array<int, 6> numbers = {1, 2, 3, 4, 5, 6 };

    span<int> spanNumbers(numbers);
    spanNumbers = replaceHalvesWith0sAnd1s(spanNumbers);

    printSpan(spanNumbers);

    return 0;
}
