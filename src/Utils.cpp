#include "../include/Utils.h"

#include <iostream>
#include <cstdlib>

using namespace std;


void clearScreen()
{
    system("cls");
}


void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}