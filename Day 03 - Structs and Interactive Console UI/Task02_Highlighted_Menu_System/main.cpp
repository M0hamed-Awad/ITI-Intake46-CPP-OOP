#include <iostream>
#include <windows.h>
#include <conio.h>
#include <array>

using namespace std;

int main()
{
    array<string, 4> menuOptions = {"New", "Display", "Display All", "Exit"};
    int selectedIndex = 0;
    bool isFinished = false;

    // Drawing the Main Menu
    cout << "Highlighted Form\n"
         << "----------------\n" << endl;

    for (int i = 0; i < menuOptions.size(); i++)
    {
        // Highlight the Selected Index
        if(i == selectedIndex)
        {
            cout << "\033[31m" << i+1 << ". " << menuOptions[i] << "\n";
        }
        // Not Selected Options
        else
        {
            cout << "\033[0m" << i+1 << ". " << menuOptions[i] << "\n";
        }
    }

    while(!isFinished)
    {
        // Get a single key press.
        int ch = _getch();

        if (ch == 224)
        {
            int arrowKey = _getch();

            // Detect the UP arrow, 72
            if(arrowKey == 72)
            {
                // Updating the Index Value
                selectedIndex--;
                if (selectedIndex < 0) selectedIndex = menuOptions.size() - 1;
            }

            // Detect the DOWN arrow, 80
            else if(arrowKey == 80)
            {
                // Updating the Index Value
                selectedIndex++;
                if (selectedIndex >= menuOptions.size()) selectedIndex = 0;
            }

            Sleep(150);

            // --- Re-Drawing the Main Menu again ---
            // \x1B[2J clears screen, \x1B[H moves cursor to top-left
            cout << "\x1B[2J\x1B[H";
            cout << "Highlighted Form\n----------------\n\n";
            for (int i = 0; i < menuOptions.size(); i++)
            {
                if(i == selectedIndex)
                {
                    cout << "\033[31m" << i+1 << ". " << menuOptions[i] << "\n";
                }
                else
                {
                    cout << "\033[0m" << i+1 << ". " << menuOptions[i] << "\n";
                }
            }
            cout << "\033[0m";
        }

        // Detect the 'Enter' key
        if (ch == 13)
        {
            cout << "\x1B[2J\x1B[H";
            // Jumping to new pages
            switch(selectedIndex)
            {
            // ["New"] page.
            case 0:
                cout << "----------------------------\n"
                     << "You have chosen: New\n"
                     << "----------------------------\n\n"
                     << "Add the new Employee from here!";
                break;

            // ["Display"] page.
            case 1:
                cout << "----------------------------\n"
                     << "You have chosen: Display\n"
                     << "----------------------------\n\n"
                     << "The Employee data is here!";
                break;

            // ["Display All"] page.
            case 2:
                cout << "----------------------------\n"
                     << "You have chosen: Display All\n"
                     << "----------------------------\n\n"
                     << "All the Employees are here!";
                break;

            // Ending the Program.
            case 3:
                cout << "----------------------------\n"
                     << "The program will be ended ...\n"
                     << "----------------------------\n\n"
                     << "Bye";
                Sleep(100);
                cout << ". ";
                Sleep(100);
                cout << ". ";
                Sleep(100);
                cout << ". \n";
                Sleep(700);
                isFinished = true;
            }

            // Wait for any key press to go back
            cout << "\n\nPress any key to continue ...";
            _getch();

            // --- Re-Drawing the main menu again ---
            cout << "\x1B[2J\x1B[H";
            cout << "Highlighted Form\n----------------\n\n";
            for (int i = 0; i < menuOptions.size(); i++)
            {
                if(i == selectedIndex)
                {
                    cout << "\033[31m" << i+1 << ". " << menuOptions[i] << "\n";
                }
                else
                {
                    cout << "\033[0m" << i+1 << ". " << menuOptions[i] << "\n";
                }
            }
            Sleep(150);
            cout << "\033[0m";
        }

        // Detect ESC key, 27
        if (ch == 27)
        {
            system("CLS");
            cout << "----------------------------\n"
                 << "The program will be ended ...\n"
                 << "----------------------------\n\n"
                 << "Bye";
            Sleep(100);
            cout << ". ";
            Sleep(100);
            cout << ". ";
            Sleep(100);
            cout << ". \n";
            Sleep(700);
            isFinished = true;
        }

    }
    return 0;
}
