#include <iostream>
#include <string>
#include <conio.h>
#include <array>
#include <iomanip>

using namespace std;

// Arrow keys
const int KEY_UP = 72;
const int KEY_DOWN = 80;
const int KEY_LEFT = 75;
const int KEY_RIGHT = 77;

// Enter key
const int ENTER = 13;

// Number of Employees
const int NUM_OF_EMPLOYEES = 1;

// Form Row Positions
const int EMPLOYEE_FORM_1ST_ROW_POS = 4;
const int EMPLOYEE_FORM_2ND_ROW_POS = 5;

struct Employee
{
    string name;
    int age;
    float salary;
    string department;
};

// Positions (row, col) of the Form Fields
int const positions[4][2] =
{
    // row               // col
    {EMPLOYEE_FORM_1ST_ROW_POS, 7}, // Name
    {EMPLOYEE_FORM_1ST_ROW_POS, 36}, // Age
    {EMPLOYEE_FORM_2ND_ROW_POS, 9}, // Salary
    {EMPLOYEE_FORM_2ND_ROW_POS, 43} // Department
};

int main()
{
    array<Employee, NUM_OF_EMPLOYEES> employees;
    string inputs[4] = {"", "", "", ""}; // Name, Age, Salary, Department


    for (int i = 0; i < NUM_OF_EMPLOYEES; i++)
    {
        Employee emp;
        int currentField = 0;
        bool finished = false;

        // Clearing Form Data for the Next Employee
        for (int j = 0; j < 4; j++)
            inputs[j].clear();

        cout << "\x1B[2J\x1B[H";
        cout << "Employee Form (" << i + 1 << "/" << NUM_OF_EMPLOYEES << ")\n";
        cout << "----------------------------------\n\n";

        // Draw the form, with a certain width or space for each field
        cout <<setw(30) << left << "Name: ";
        cout <<setw(30) << left << "Age: " << endl;
        cout <<setw(30) << left << "Salary: ";
        cout <<setw(30) << left << "Department: " << endl;

        while(!finished)
        {
            // Move cursor to current field
            cout << "\033[" << positions[currentField][0] << ";" // Row
                 <<  positions[currentField][1] + inputs[currentField].length() << "H"; // Col, to the last Char entered


            int ch = _getch();

            if (ch == 224)
            {
                ch = _getch();

                // Moving based Up and Down keys
                if(ch == KEY_DOWN || ch == KEY_UP)
                {
                    currentField = (currentField + 2) % 4;
                }

                // Moving based Right and Left keys
                else if (ch == KEY_RIGHT || ch == KEY_LEFT)
                {
                    if (currentField == 1 || currentField == 3)
                        currentField = (currentField - 1) % 4;
                    else
                        currentField = (currentField + 1) % 4;
                }
            }

            else if (ch == 13)   // ENTER
            {
                // Move to the Next Field
                if (currentField < 3)
                    currentField++;
                else
                    finished = true; // last field -> done
            }

            else if (ch == 8)
            {
                if (!inputs[currentField].empty())
                {
                    // Remove the last char in a string from the inputs
                    inputs[currentField].pop_back();
                    // Empty String to Delete the Last char
                    // The last Backspace to position the cursor in the right place
                    // Backspace + " " + Backspace
                    cout << "\b \b";
                }
            }

            else
            {
                // Normal character
                inputs[currentField] += ch;
                cout << static_cast<char>(ch);
            }
        }

        emp.name = inputs[0];
        emp.age = stoi(inputs[1]);
        emp.salary = stof(inputs[2]);
        emp.department = inputs[3];
        employees[i] = emp;
    }



    // Show all entered data
    system("CLS");
    cout << "_________________________________"
         << "All Employees Data Has Been Saved Successfully!"
         << "_________________________________\n\n\n";

    cout << "All Employees Data:\n";
    cout << "----------------------------------\n";

    for (int i = 0; i < NUM_OF_EMPLOYEES; i++)
    {
        cout << "Employee " << i + 1 << ":\n";
        cout << "Name: " << employees[i].name << "\n";
        cout << "Age: " << employees[i].age << "\n";
        cout << "Salary: " << employees[i].salary << "\n";
        cout << "Department: " << employees[i].department << "\n";
        cout << "----------------------------------\n\n";
    }

    return 0;
}
