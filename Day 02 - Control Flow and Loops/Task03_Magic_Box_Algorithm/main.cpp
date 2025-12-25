#include <iostream>
#include <windows.h>

using namespace std;

int main()
{
    int boxSize, row, col, color;
    cout << "Please enter the magic box size (odd number): ";
    cin >> boxSize;

    if (boxSize % 2 == 0)
    {
        cout << "The magic box size must be an odd number!" << endl;
    }
    else
    {
        // Initial position for 1, at TOP + MIDDLE
        row = 1;
        col = (boxSize + 1) / 2;

        for(int i = 1; i <= boxSize * boxSize; i++)
        {
            // Color of each cell, from 50 to 231 (bright range)
            color = 50 + (i * 15) % 182;

            // "\033[ << colorCode >> m" --> Normal coloring, from 31 to 36
            // "\033[38;5; << colorCode >> m" --> 256 coloring, from 0 to 255.
            cout << "\033[" << row + 2 << ";" << (col * 4) << "H"
                 << "\033[38;5;" << color << "m" << i;

            Sleep(200);


            // Next Position Cases
            // Previous number is a multiple of Box Size: Move Down
            if (i % boxSize == 0)
            {
                row++;
                if (row > boxSize) row = 1;
            }

            // Normal move: UP + RIGHT
            else
            {
                row--;
                col++;

                // Out of Vertical Boundary, from TOP to BOTTOM
                if(row < 1) row = boxSize;

                // Out of Horizontal Boundary, from RIGHT to LEFT
                if (col > boxSize) col = 1;
            }
        }
        // reset coloring
        cout << "\033[0m";
        cout << "\n\n";
    }

    return 0;
}
