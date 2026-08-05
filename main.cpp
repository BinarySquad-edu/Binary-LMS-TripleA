#include <iostream>
#include <vector>

#include "include/FileManager.h"
#include "include/Auth.h"

#include "include/AdminMenu.h"
#include "include/ProfessorMenu.h"
#include "include/StudentMenu.h"

#include "include/Utils.h"

using namespace std;


int main()
{
    initializeDefaultFiles();

    vector<User> users = loadUsers();

    int choice;


    while (true)
    {
        clearScreen();

        cout << "\n===== Binary LMS =====\n";
        cout << "1. Sign In\n";
        cout << "2. Exit Program\n";
        cout << "Choice: ";

        cin >> choice;


        if (choice == 1)
        {
            clearScreen();

            int userIndex = login(users);


            if (userIndex == -1)
            {
                pauseScreen();
                continue;
            }


            User currentUser = users[userIndex];


            clearScreen();


            if (currentUser.role == ADMIN)
            {
                showAdminMenu();
            }
            else if (currentUser.role == PROFESSOR)
            {
                showProfessorMenu();
            }
            else if (currentUser.role == STUDENT)
            {
                showStudentMenu();
            }

            cout << "\nPress Enter to return to login...";
            cin.ignore();
            cin.get();
        }


        else if (choice == 2)
        {
            clearScreen();

            cout << "Goodbye!\n";

            break;
        }


        else
        {
            cout << "\nInvalid choice.\n";

            pauseScreen();
        }
    }

    return 0;
}