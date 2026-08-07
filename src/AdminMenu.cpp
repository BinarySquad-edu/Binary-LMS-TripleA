#include "../include/AdminMenu.h"
#include "../include/User.h"
#include "../include/Course.h"
#include "../include/Classes.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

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
        cout << "2. Manage Courses\n";
        cout << "3. Manage Classes\n";
        cout << "4. View GPA & Top 3\n";
        cout << "5. Log Out\n";

        cout << "Choice: ";
        choice = getValidChoice(1,5);


        if(choice == 5)
        {
            break;
        }


        switch(choice)
        {
        case 1:
            showUserManagementMenu();
            break;

        case 2:
            showCourseManagementMenu();
            break;

        case 3:
            showClassManagementMenu();
            break;

        case 4:
            cout << "GPA Ranking selected\n";
            system("pause");
            break;
        }


        system("pause");
    }
}

