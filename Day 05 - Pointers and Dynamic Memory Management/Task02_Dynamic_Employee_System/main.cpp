#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>
#include <array>
#include <iomanip>
#include <memory>

using namespace std;

// Don't go to Add new Employee Page if the number of employees entered = total number of employees entered by the user



// ---------------------- Constants ----------------------
// Arrow Keys
const int KEY_UP = 72;
const int KEY_DOWN = 80;
const int KEY_LEFT = 75;
const int KEY_RIGHT = 77;

// Special Keys
const int ENTER_KEY = 13;
const int BACKSPACE_KEY = 8;
const int ESC_KEY = 27;

// Employee Form Row Positions
const int EMPLOYEE_FORM_1ST_ROW_POS = 4;
const int EMPLOYEE_FORM_2ND_ROW_POS = 5;
const int EMPLOYEE_FORM_3RD_ROW_POS = 6;

//Employee Form Constants
const array<string, 4> formFieldsNames = {"Name", "Age", "Salary", "Department"};

const array<array<int, 2>, 4> positions = {{ // Positions (row, col) of the Form Fields
        {EMPLOYEE_FORM_1ST_ROW_POS, 7},
        {EMPLOYEE_FORM_1ST_ROW_POS, 36},
        {EMPLOYEE_FORM_2ND_ROW_POS, 9},
        {EMPLOYEE_FORM_2ND_ROW_POS, 43},
    }
};

// Main Menu Constants
const array<string, 4> menuOptions = {"New", "Display", "Display All", "Exit"};

// ---------------------- Structs ----------------------

struct Employee
{
    int id;
    string name;
    int age;
    float salary;
    string department;
};

// ---------------------- Global Variables ----------------------

// Number of Employee in the System
int totalNumberOfEmployees;

unique_ptr<Employee[]> employees;

array<string, 4> inputs = {"", "", "", ""};

// Tracking Current Employee Index, for Adding new Employee with the correct ID
int currentEmployeeIndex = 0;

int currentMainMenuSelectedIndex = 0;

// ---------------------- Function Prototypes ----------------------

int takeNumberOfEmployees()
{
    int numEmployees;
    cout << "Before we can start, Please enter number of employees (1 - 10): ";
    cin >> numEmployees;

    if(numEmployees >= 1 && numEmployees <= 10)
        return numEmployees;
    else
        cout << "Invalid Number of Employees, must be from 1 to 10 only.";
}

// ---------- Screen & Menu Core ----------
void clearScreen();
void displayMainMenu();
void highlightSelectedOption(int);
void handleHighlightingOptions();
void drawMenu();

// ---------- Menu Navigation ----------
void handleUpKeyForMenu();
void handleDownKeyForMenu();
void handleArrowKeysForMenu();
void handleMenuNavigation(bool &);
void handleEnterKeyForMenu(bool &);
void goToExitPage(bool &);
void jumpingToPages(bool &);
void pressAnyKeyToGoBackToMenu();

// ---------- Employee Form Page ----------
void goToAddNewEmployeePage();
void drawEmployeeForm();
void drawFormFields();
void drawFormFieldWithCertainWidth(int, string);
void moveCursor(int, int);

// ---------- Employee Form Key Handling ----------
void handleArrowKeysForForm(int &);
void handleUpDownArrowKeysForEmployeeForm(int &);
void handleRightLeftArrowKeysForEmployeeForm(int &);

void handleEnterKeyForForm(int &, bool &);
void handleBackspaceKeyForForm(array<string, 4> &, int);
void handleEscKeyForForm();

// ---------- Employee Adding Logic ----------
void addNewEmployeeForm();
void handleAddingNewEmployeeForm();
bool isNumberOfEmployeesValid();
void clearFormData(array<string, 4> &);
void storeNewEmployeeData();
void handleCursorPositioningForForm(int);
void caculateRowAndColForCurrentFieldPosition(int &, int &, int);
void handleFormKeys(int &, bool &);
void storeEmpolyeeDataInputFromUser(int, int);
Employee fillingEmployeeData(array<string, 4>);
void displayEmployeeAddedSuccessfully();

// ---------- Display Single Employee ----------
void goToDisplayEmployeePage();
int getEmployeeIdInput();
bool isEmployeeIdInValidBoundaries(int);
void displaySingleEmployeeData(int);

// ---------- Display All Employees ----------
void goToDisplayAllEmployeesPage();
void displayAllEmployeesData(unique_ptr<Employee[]> &employees);




// ---------------------- Main ----------------------
int main()
{
    totalNumberOfEmployees = takeNumberOfEmployees();
    employees = make_unique<Employee[]>(totalNumberOfEmployees);

    displayMainMenu();
    return 0;
}

// ---------------------- Screen & Menu ----------------------
void clearScreen()
{
    // \x1B[2J clears screen, \x1B[H moves cursor to top-left
    // cout << "\x1B[2J\x1B[H";
    system("CLS");
}

void displayMainMenu()
{
    bool isFinished = false;
    while (!isFinished)
    {
        // Drawing the Main Menu
        drawMenu();
        handleMenuNavigation(isFinished);
    }
}

void highlightSelectedOption(int currentIndex)
{
    // Highlighted Options = Red, otherwise = White
    cout << "\033[" << ((currentIndex == currentMainMenuSelectedIndex) ? 31 /* Selected Option */ : 0 /* Not Selected Option */)
         << "m" << (currentIndex + 1) << ". " << menuOptions[currentIndex] << "\n";
}

void handleHighlightingOptions()
{
    // Color every Option in the Menu
    for (int i = 0; i < menuOptions.size(); i++)
        highlightSelectedOption(i);
}

void drawMenu()
{
    clearScreen();

    // Menu Title
    cout << "Highlighted Form\n----------------\n\n";

    handleHighlightingOptions();

    // Reset Coloring
    cout << "\033[0m";
}

void handleMenuNavigation(bool &isFinished)
{
    int ch = _getch();
    // Detect Arrow Keys
    if (ch == 224) handleArrowKeysForMenu();
    // Detect the 'ENTER' key
    if (ch == ENTER_KEY) handleEnterKeyForMenu(isFinished);
    // Detect 'ESC' key
    if (ch == ESC_KEY) goToExitPage(isFinished);
}

void handleUpKeyForMenu()
{
    // Updating the Index Value
    currentMainMenuSelectedIndex--;
    if (currentMainMenuSelectedIndex < 0) // For Circular Functionality
        currentMainMenuSelectedIndex = menuOptions.size() - 1;
}

void handleDownKeyForMenu()
{
    // Updating the Index Value
    currentMainMenuSelectedIndex++;
    if (currentMainMenuSelectedIndex >= menuOptions.size()) // For Circular Functionality
        currentMainMenuSelectedIndex = 0;
}

void handleArrowKeysForMenu()
{
    int arrowKey = _getch();
    // Detect the UP arrow
    if (arrowKey == KEY_UP) handleUpKeyForMenu();
    // Detect the DOWN arrow
    else if (arrowKey == KEY_DOWN) handleDownKeyForMenu();
}

void goToExitPage(bool &isFinished)
{
    clearScreen();
    cout << "----------------------------\n"
         << "The program will be ended ...\n"
         << "----------------------------\n\n"
         << "Bye";
    Sleep(100);
    // 3-Dots Animation
    cout << ". ";
    Sleep(100);
    cout << ". ";
    Sleep(100);
    cout << ". \n";
    Sleep(250);
    isFinished = true;
}

void pressAnyKeyToGoBackToMenu()
{
    // Wait for any key press to go back
    cout << "\n\nPress any key to continue ...";
    _getch();
}

void handleEnterKeyForMenu(bool &isFinished)
{
    // Jumping to new pages
    jumpingToPages(isFinished);

    // drawMenu();
}

void jumpingToPages(bool &isFinished)
{
    // ["Add New Employee"] page.
    if(currentMainMenuSelectedIndex == 0)
    {
        goToAddNewEmployeePage();
    }

    // ["Display Employee Data"] page.
    else if(currentMainMenuSelectedIndex == 1)
    {
        goToDisplayEmployeePage();
    }

    // ["Display All Employees Data"] page.
    else if(currentMainMenuSelectedIndex == 2)
    {
        goToDisplayAllEmployeesPage();
    }

    // Ending the Program.
    else if(currentMainMenuSelectedIndex == 3)
    {
        goToExitPage(isFinished);
    }
}

// ---------------------- Employee Form ----------------------
void goToAddNewEmployeePage()
{
    // Draw the Employee Form
    drawEmployeeForm();

    // Page Content
    addNewEmployeeForm();
}

void drawEmployeeForm()
{
    clearScreen();

    // Form Title
    cout << "Employee Form\n----------------------------------\n\n";

    // Draw the form
    drawFormFields();
}

void drawFormFields()
{
    for (int i = 0; i < formFieldsNames.size(); i++)
    {
        // Draw the form Fields with a certain width or space for each Field
        drawFormFieldWithCertainWidth(30, formFieldsNames.at(i));

        // Go to a new Line every 2 Fields per Row
        if ((i + 1) % 2 == 0) cout << endl;
    }
}

void drawFormFieldWithCertainWidth(int width, string fieldText)
{
    // Draw a Single Field
    cout << setw(width) << left << fieldText + ": ";
}

void moveCursor(int row, int col)
{
    // Move Cursor to a certain Position (Row, Col)
    cout << "\033[" << row << ";" << col << "H";
}

void handleEscKeyForForm()
{
    // Back to Main Menu
    currentMainMenuSelectedIndex = 0;
    displayMainMenu();
}

void handleArrowKeysForForm(int &currentField)
{
    char ch = _getch();

    // Detect Up & Down Arrow Keys
    if (ch == KEY_DOWN || ch == KEY_UP)
        handleUpDownArrowKeysForEmployeeForm(currentField);

    // Detect Up & Down Arrow Keys
    else if (ch == KEY_RIGHT || ch == KEY_LEFT)
        handleRightLeftArrowKeysForEmployeeForm(currentField);
}

void handleUpDownArrowKeysForEmployeeForm(int &currentField)
{
    currentField = (currentField + 2) % formFieldsNames.size();
}

void handleRightLeftArrowKeysForEmployeeForm(int &currentField)
{
    // From Most Left to the Most Right
    if (currentField % 2 == 0) currentField++;

    // From Most Right to the Most Left
    else currentField--;
}

void handleEnterKeyForForm(int &currentField, bool &finished)
{
    // 'ENTER' is pressed but when we are NOT in the Last Field => So GO TO the Next Field
    if (currentField < 3) currentField++;

    // Last Field & 'ENTER' is pressed
    else finished = true; // Done Adding the Employee
}

void handleBackspaceKeyForForm(array<string, 4> &inputs, int currentField)
{
    // If not Empty then Delete, Else do noting
    if (!inputs[currentField].empty())
    {
        // Remove the last char in a string from the inputs
        inputs[currentField].pop_back();

        // Backspace to position the cursor on the Last Char
        // Empty String to Delete the Last char (By Replacing it)
        // The last Backspace to position the cursor in the right place
        cout << "\b \b";         // Backspace + " " + Backspace
    }
}

// ---------------------- Employee Logic ----------------------

void addNewEmployeeForm()
{
    handleAddingNewEmployeeForm();
}

void handleAddingNewEmployeeForm()
{
    int currentField = 0;
    bool finished = false;

    while (!finished)
    {
        // Adjusting Cursor Position
        handleCursorPositioningForForm(currentField);
        // Handling Keys Clicks
        handleFormKeys(currentField, finished);
    }
    // Adding New Employee
    storeNewEmployeeData();
}

void handleFormKeys(int &currentField, bool &finished)
{
    int ch = _getch();
    // Detect Arrow Keys
    if (ch == 224) handleArrowKeysForForm(currentField);
    // Detect the 'BACKSPACE' key
    else if (ch == BACKSPACE_KEY) handleBackspaceKeyForForm(inputs, currentField);
    // Detect the 'ENTER' key
    else if (ch == ENTER_KEY) handleEnterKeyForForm(currentField, finished);
    // Detect 'ESC' key
    else if (ch == ESC_KEY) handleEscKeyForForm();
    // Normal Character
    else storeEmpolyeeDataInputFromUser(currentField, ch);
}

void storeEmpolyeeDataInputFromUser(int currentField, int ch)
{
    // Store data into the Inputs Array
    inputs[currentField] += ch;
    // Display data Visually
    cout << static_cast<char>(ch);
}


void handleCursorPositioningForForm (int currentField)
{
    // Getting  position of the Current Field
    int row, col;
    caculateRowAndColForCurrentFieldPosition(row, col, currentField);

    // Moving the Cursor to the Currently Active Field
    moveCursor(row, col);
}

void caculateRowAndColForCurrentFieldPosition(int &row, int &col, int currentField)
{
    // Getting the Row
    row = positions.at(currentField).at(0);

    // Getting the Column, To the {Last Char} entered;
    col = positions.at(currentField).at(1) + inputs[currentField].length();
}

void storeNewEmployeeData()
{
    employees[currentEmployeeIndex] = fillingEmployeeData(inputs);

    currentEmployeeIndex++;
    clearFormData(inputs);
    displayEmployeeAddedSuccessfully();
}

Employee fillingEmployeeData(array<string, 4> employeeData)
{
    // Creating an Employee with the right Data
    Employee emp;
    emp.id = currentEmployeeIndex + 1;
    emp.name = employeeData[0];
    emp.age = stoi(employeeData[1]);
    emp.salary = stof(employeeData[2]);
    emp.department = employeeData[3];
    return emp;
}

void clearFormData(array<string, 4> &formData)
{
    // Clearing each Input Value
    for (auto &fieldValue : formData)
        fieldValue.clear();
}

void displayEmployeeAddedSuccessfully()
{
    clearScreen();
    cout << "____________________________ Employee Added Successfully! ____________________________" << endl;
    pressAnyKeyToGoBackToMenu();
    drawMenu();
}

// ---------------------- Display Pages ----------------------
void goToDisplayEmployeePage()
{
    clearScreen();

    // Getting the Employee Data
    int empId = getEmployeeIdInput();

    // Invalid ID
    if (!isEmployeeIdInValidBoundaries(empId))
        cout << "\nThe Employee ID is Invalid!\nIt must be from 1 to 5.";

    // Display the Employee with that ID, IF EXIST
    else
        displaySingleEmployeeData(empId);

    pressAnyKeyToGoBackToMenu();
}

int getEmployeeIdInput()
{
    int empId;
    cout << "Please enter the Employee ID (from 1 to " << totalNumberOfEmployees << "): ";
    cin >> empId;
    return empId;
}

bool isEmployeeIdInValidBoundaries(int empId)
{
    // ID must be from 1 to Number of Employees (index => 0 to Number of Employees - 1, ID = index + 1)
    return empId >= 1 && empId <= totalNumberOfEmployees;
}

void displaySingleEmployeeData(int empId)
{
    Employee emp = employees[empId - 1];

    // Show a certain Employee data
    // If there is an Employee for real, by checking if has a name or not
    if (!emp.name.empty())
    {
        cout << "\n\nEmployee (" << emp.id << ") Data:\n--------------------\n\n";
        cout << "ID: " << emp.id << "\n";
        cout << "Name: " << emp.name << "\n";
        cout << "Age: " << emp.age << "\n";
        cout << "Salary: " << emp.salary << "\n";
        cout << "Department: " << emp.department << "\n";
    }
    // Else means that the employee with that ID is not entered yet.
    else
        cout << "\nThere is no Employee with the ID: " << empId << " right now!";
}

void goToDisplayAllEmployeesPage()
{
    clearScreen();
    displayAllEmployeesData(employees);
    pressAnyKeyToGoBackToMenu();
}

void displayAllEmployeesData(unique_ptr<Employee[]> &employees)
{
    clearScreen();

    // Show all Entered Employees data
    if (currentEmployeeIndex != 0)
    {
        cout << "All Employees Data:\n----------------------------------\n";
        for (int i = 0; i < totalNumberOfEmployees; i++)
        {
            // If there is an Employee already at this Position
            if (!employees[i].name.empty())
            {
                cout << "Employee " << i + 1 << ":\n";
                cout << "Name: " << employees[i].name << "\n";
                cout << "Age: " << employees[i].age << "\n";
                cout << "Salary: " << employees[i].salary << "\n";
                cout << "Department: " << employees[i].department << "\n";
                cout << "----------------------------------\n\n";
            }
        }
    }

    // Zero Employees
    else
        cout << "There are no employees yet!";
}
