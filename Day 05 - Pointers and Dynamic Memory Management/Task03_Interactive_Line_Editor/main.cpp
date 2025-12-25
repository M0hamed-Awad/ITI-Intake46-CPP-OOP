#include <iostream>
#include <conio.h>
#include <vector>

using namespace std;

// ---------------------- Constants ----------------------
// Arrow Keys
const int KEY_UP = 72;
const int KEY_DOWN = 80;
const int KEY_LEFT = 75;
const int KEY_RIGHT = 77;

// Special Keys
const int ENTER_KEY = 13;
const int ESC_KEY = 27;
const int HOME_KEY = 71;
const int END_KEY = 79;
const int BACKSPACE_KEY = 8;
const int DELETE_KEY = 127;

// Number of Characters Reserved on the Screen
const int reservedSpace = 20;


const int HIGHLIGHTED_AREA_START_ROW = 5;
const int HIGHLIGHTED_AREA_START_COL = 1;

const string GRAY_BG = "\033[100;97m";
const string RESET_COLORING = "\033[0m";



// ---------------------- Global Variables ----------------------

// User Input String

char inputArr[reservedSpace];

// Pointers
char* pStart; // Beginning, inputArr[0]
char* pEnd; // Last (Valid Position) Element, inputArr[19]
char* pCursor; // Current Typing Position.

int currentSize;

int currentCol = 1;

// ---------------------- Functions Prototypes ----------------------

void moveCursor(int row, int col)
{
    // Move Cursor to a certain Position (Row, Col)
    cout << "\033[" << row << ";" << col << "H";
}

void highlightTextArea() {
    // Move the Cursor to the Text Area Position
    moveCursor(HIGHLIGHTED_AREA_START_ROW, HIGHLIGHTED_AREA_START_COL);

    // Set Background Color
    cout << GRAY_BG;

    //Highlight the Background
    for (int i = 0; i < reservedSpace; ++i) cout << " ";

    // Reset Coloring
    cout << RESET_COLORING;
}

void reDrawLine()
{
    // 1. Go to the start of the line
    moveCursor(HIGHLIGHTED_AREA_START_ROW, HIGHLIGHTED_AREA_START_COL);

    // 2. Set highlight color
    cout << GRAY_BG;

    // 3. Print the ENTIRE buffer
    //    We don't print " ", we print what's in our data
    for(int i = 0; i < reservedSpace; i++)
    {
        cout << inputArr[i];
    }

    // 4. Reset color
    cout << RESET_COLORING;

    // 5. This is the magic!
    //    Use pointer arithmetic to find the cursor's column.
    int physicalCol = pCursor - pStart; // (e.g., addr[5] - addr[0] = 5)

    // 6. Move the physical cursor to match our pCursor
    moveCursor(HIGHLIGHTED_AREA_START_ROW, HIGHLIGHTED_AREA_START_COL + physicalCol);
}

// Handles 'a', 'b', 'c', etc.
void handleNormalCharacterInput(char inputChar)
{
    // 1. Check if there is room in the buffer
    if (currentSize < reservedSpace)
    {
        // 2. Shift all characters from the end of the text
        //    back to the cursor, one spot to the right.
        char* pShifter = pStart + currentSize;
        while (pShifter > pCursor)
        {
            *pShifter = *(pShifter - 1); // *addr[5] = *addr[4]
            pShifter--;
        }

        // 3. Insert the new character at the cursor
        *pCursor = inputChar;

        // 4. Update size and move cursor
        currentSize++;
        pCursor++;
    }
    // Else: Buffer is full, do nothing (or beep)
}

// Handles 'Left Arrow'
void handleLeftKey()
{
    if (pCursor > pStart) // If we aren't at the beginning
    {
        pCursor--;        // Move the pointer one step to the left
    }
}

// Handles 'Right Arrow'
void handleRightKey()
{
    if (pCursor < pStart + currentSize)   // If we aren't at the end
    {
        pCursor++;        // Move the pointer one step to the right
    }
}

// Handles 'Home'
void handleHomeKey()
{
    pCursor = pStart; // Move pointer to the beginning
}

// Handles 'End'
void handleEndKey()
{
    pCursor = pStart + currentSize; // Move pointer to the last valid spot
}

// Handles 'Backspace'
void handleBackspaceKey()
{
    // 1. Check if we are at the beginning
    if (pCursor > pStart)
    {
        // 2. Move cursor back first
        pCursor--;

        // 3. Shift all characters from the right of the
        //    cursor, one spot to the left.
        char* pShifter = pCursor;
        while (pShifter < pStart + currentSize - 1)
        {
            *pShifter = *(pShifter + 1); // *addr[1] = *addr[2]
            pShifter++;
        }

        // 4. Update size
        currentSize--;

        // 5. Erase the last character (which is now a duplicate)
        *(pStart + currentSize) = ' ';
    }
}


void handleTextLine()
{
    bool isFinished = false;
    reDrawLine(); // Initial draw before any keys are pressed

    while(!isFinished)
    {
        int ch = _getch();

        // Special key (224 or 0 prefix)
        if (ch == 224 || ch == 0)
        {
            ch = _getch(); // Get the *actual* key code
            switch(ch)
            {
                case KEY_LEFT:  handleLeftKey();  break;
                case KEY_RIGHT: handleRightKey(); break;
                case HOME_KEY:  handleHomeKey();  break;
                case END_KEY:   handleEndKey();   break;
            }
        }
        // Backspace
        else if (ch == BACKSPACE_KEY)
        {
            handleBackspaceKey();
        }
        // Enter
        else if (ch == ENTER_KEY)
        {
            isFinished = true;
        }
        // Normal character
        else if (ch >= 32 && ch <= 126) // Check for printable chars
        {
            handleNormalCharacterInput(ch);
        }

        // After any key, redraw the line (unless we're done)
        if (!isFinished)
        {
            reDrawLine();
        }
    }

    // --- Cleanup after loop ---
    // Move cursor to a new line
    moveCursor(HIGHLIGHTED_AREA_START_ROW + 2, 1);

    // Print the final result (without trailing spaces)
    cout << "You entered: ";
    for(int i = 0; i < reservedSpace; i++)
    {
        if(inputArr[i] == ' ' && i > 0) {
            // A simple way to stop printing trailing spaces
            // A better way is to add a null terminator '\0'
            break;
        }
        cout << inputArr[i];
    }
    cout << endl;
}

int main()
{
    // 1. Initialize the buffer (fill with spaces)
    for(int i = 0; i < reservedSpace; i++)
    {
        inputArr[i] = '_';
    }

    // 2. Initialize the pointers
    pStart = inputArr;          // or just pStart = inputBuffer;
    pEnd = &inputArr[reservedSpace - 1]; // Points to the 19th element
    pCursor = pStart;                  // Start the cursor at the beginning
    currentSize = 0;

    cout << "Welcome to the Line Editor program!" << endl;
    cout << "-----------------------------------" << endl;

    cout << "\nStart Typing in the Highlighted Area:" << endl;
    highlightTextArea();

    // 3. CALL YOUR MAIN LOOP!
    handleTextLine();

    // ... cleanup after loop ...
    cout << "\n";
    return 0;
}
