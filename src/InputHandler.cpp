#include "../include/InputHandler.h"

#include <iostream>

using namespace std;


int getValidChoice(int min, int max)
{
    int choice;

    while(true)
    {
        cin >> choice;

        if(cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input. Try again: ";
            continue;
        }


        if(choice < min || choice > max)
        {
            cout << "Choose between "
                << min
                << " and "
                << max
                << ": ";

            continue;
        }


        return choice;
    }
}