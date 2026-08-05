#include "../include/AdminMenu.h"

#include <iostream>

using namespace std;

void showAdminMenu()
{
    int choice;

    while(true)
    {
        system("cls");

        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Manage Users\n";
        cout << "2. Manage Classes\n";
        cout << "3. View GPA & Top 3\n";
        cout << "4. Log Out\n";

        cout << "Choice: ";
        cin >> choice;


        if(choice == 4)
        {
            break;
        }


        switch(choice)
        {
            case 1:
                cout << "Manage Users selected\n";
                break;

            case 2:
                cout << "Manage Classes selected\n";
                break;

            case 3:
                cout << "GPA Ranking selected\n";
                break;

            default:
                cout << "Invalid choice\n";
        }


        system("pause");
    }
}