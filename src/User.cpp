#include "../include/User.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

#include <iostream>
#include <vector>
#include <limits>
#include <cctype>

using namespace std;


Role selectRole();
void showUserManagementMenu();
void viewUsers();
void addUser();
void editUser();
void deleteUser();


Role selectRole()
{
    while(true)
    {
        int roleChoice;

        cout << "\nSelect Role:\n";
        cout << "1. Admin\n";
        cout << "2. Professor\n";
        cout << "3. Student\n";
        cout << "Choice: ";

        roleChoice = getValidChoice(1,3);

        if(roleChoice == 1)
            return ADMIN;

        if(roleChoice == 2)
            return PROFESSOR;

        if(roleChoice == 3)
            return STUDENT;
    }
}

void showUserManagementMenu()
{
    int choice;

    while (true)
    {
        system("cls");

        cout << "\n===== USER MANAGEMENT =====\n";
        cout << "1. Add User\n";
        cout << "2. Edit User\n";
        cout << "3. Delete User\n";
        cout << "4. View Users\n";
        cout << "5. Back\n";

        cout << "Choice: ";
        choice = getValidChoice(1,5);


        if(choice == 5)
        {
            break;
        }


        switch (choice)
        {
            case 1:
                addUser();
                break;

            case 2:
                editUser();
                break;

            case 3:
                deleteUser();
                break;

            case 4:
                viewUsers();
                break;

            case 5:
                return;

            default:
                cout << "\nInvalid choice.\n";
                system("pause");
        }
    }
}

void viewUsers()
{
    system("cls");

    vector<User> users = loadUsers();

    cout << "\n===== USERS =====\n\n";

    for (const User& user : users)
    {
        if (!user.isActive)
            continue;

        cout << "ID: " << user.id << endl;
        cout << "Name: "
            << user.firstName
            << " "
            << user.lastName
            << endl;

        cout << "ID Number: "
            << user.idNumber
            << endl;

        cout << "Role: ";

        if (user.role == ADMIN)
            cout << "Admin";
        else if (user.role == PROFESSOR)
            cout << "Professor";
        else
            cout << "Student";

        cout << "\n---------------------\n";
    }

    system("pause");
}

void addUser()
{
    system("cls");


    vector<User> users = loadUsers();


    User newUser;



    newUser.role = selectRole();



    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    do
    {
        cout << "\nFirst Name: ";

        getline(cin, newUser.firstName);


        if(newUser.firstName.empty())
        {
            cout << "First name cannot be empty.\n";
        }


    }while(newUser.firstName.empty());





    do
    {
        cout << "Last Name: ";

        getline(cin, newUser.lastName);


        if(newUser.lastName.empty())
        {
            cout << "Last name cannot be empty.\n";
        }


    }while(newUser.lastName.empty());





    cout << "ID Number: ";

    cin >> newUser.idNumber;





    for(const User& user : users)
    {
        if(user.idNumber == newUser.idNumber)
        {
            cout << "\nID Number already exists.\n";

            system("pause");

            return;
        }
    }





    cout << "Password: ";

    cin >> newUser.password;





    newUser.id = generateNewUserId(users);

    newUser.isActive = true;





    users.push_back(newUser);





    saveUsers(users);





    cout << "\nUser added successfully.\n";


    system("pause");
}

void editUser()
{
    system("cls");


    vector<User> users = loadUsers();



    cout << "\n===== ACTIVE USERS =====\n\n";


    for(const User& user : users)
    {
        if(user.isActive)
        {
            cout << user.id
                << " - "
                << user.firstName
                << " "
                << user.lastName
                << " (";


            if(user.role == ADMIN)
                cout << "Admin";

            else if(user.role == PROFESSOR)
                cout << "Professor";

            else
                cout << "Student";


            cout << ")\n";
        }
    }



    cout << "\n===== INACTIVE USERS =====\n\n";


    for(const User& user : users)
    {
        if(user.isActive)
            continue;


        cout << user.id
            << " - "
            << user.firstName
            << " "
            << user.lastName
            << " (";


        if(user.role == ADMIN)
            cout << "Admin";

        else if(user.role == PROFESSOR)
            cout << "Professor";

        else
            cout << "Student";


        cout << ")\n";
    }



    int id;


    cout << "\nEnter User ID: ";

    id = getValidChoice(1,100000);





    int index = findUserIndexById(users,id);





    if(index == -1)
    {
        cout << "\nUser not found.\n";

        system("pause");

        return;
    }





    User& user = users[index];


    if(!user.isActive)
    {
        char answer;


        cout << "\nUser is inactive.\n";
        cout << "Do you want to activate this user? (Y/N): ";

        cin >> answer;


        answer = toupper(answer);



        if(answer == 'Y')
        {
            user.isActive = true;


            saveUsers(users);


            cout << "\nUser activated successfully.\n";



            char continueEdit;


            cout << "Continue editing this user? (Y/N): ";

            cin >> continueEdit;


            continueEdit = toupper(continueEdit);



            if(continueEdit != 'Y')
            {
                system("pause");
                return;
            }


            cin.ignore(numeric_limits<streamsize>::max(), '\n');

        }
        else
        {
            cout << "\nOperation cancelled.\n";

            system("pause");

            return;
        }
    }


    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    string input;





    cout << "\nCurrent First Name: "
        << user.firstName;


    cout << "\nNew First Name (Enter = Keep): ";

    getline(cin,input);



    if(!input.empty())
    {
        user.firstName = input;
    }






    cout << "\nCurrent Last Name: "
         << user.lastName;


    cout << "\nNew Last Name (Enter = Keep): ";

    getline(cin,input);



    if(!input.empty())
    {
        user.lastName = input;
    }





    cout << "\nCurrent ID Number: "
         << user.idNumber;


    cout << "\nNew ID Number (Enter = Keep): ";

    getline(cin,input);



    if(!input.empty())
    {
        bool exists = false;


        for(const User& other : users)
        {
            if(other.idNumber == input && other.id != user.id)
            {
                exists = true;
                break;
            }
        }



        if(!exists)
        {
            user.idNumber = input;
        }
        else
        {
            cout << "ID Number already exists. Old value kept.\n";
        }
    }






    cout << "\nCurrent Password: "
         << user.password;


    cout << "\nNew Password (Enter = Keep): ";

    getline(cin,input);



    if(!input.empty())
    {
        user.password = input;
    }






    /*
        Main admin protection
    */


    if(user.role != ADMIN || user.id != 1)
    {

        char changeRole;


        cout << "\nChange Role? (Y/N): ";

        cin >> changeRole;


        changeRole = toupper(changeRole);



        if(changeRole == 'Y')
        {

            cout << "\n1. Admin\n";
            cout << "2. Professor\n";
            cout << "3. Student\n";


            int roleChoice;


            cout << "Choice: ";

            roleChoice = getValidChoice(1,3);



            if(roleChoice == 1)
            {
                user.role = ADMIN;
            }

            else if(roleChoice == 2)
            {
                user.role = PROFESSOR;
            }

            else if(roleChoice == 3)
            {
                user.role = STUDENT;
            }

        }

    }
    else
    {
        cout << "\nMain admin role cannot be changed.\n";
    }







    saveUsers(users);





    cout << "\nUser updated successfully.\n";


    system("pause");
}

void deleteUser()
{
    system("cls");


    vector<User> users = loadUsers();





    cout << "\n===== ACTIVE USERS =====\n\n";



    for(const User& user : users)
    {
        if(!user.isActive)
            continue;



        cout << "ID: "
             << user.id
             << " | ";


        cout << user.firstName
             << " "
             << user.lastName
             << " | ";


        cout << "ID Number: "
             << user.idNumber
             << endl;
    }





    int id;



    cout << "\nEnter User ID to delete: ";


    id = getValidChoice(1,100000);






    int index = findUserIndexById(users,id);






    if(index == -1)
    {
        cout << "\nUser not found.\n";


        system("pause");


        return;
    }






    User& user = users[index];





    if(!user.isActive)
    {
        cout << "\nUser is already inactive.\n";


        system("pause");


        return;
    }







    // Main admin protection


    if(user.role == ADMIN && user.id == 1)
    {
        cout << "\nMain admin cannot be deleted.\n";


        system("pause");


        return;
    }







    char confirm;



    cout << "\nAre you sure you want to delete "
         << user.firstName
         << " "
         << user.lastName
         << "? (Y/N): ";




    cin >> confirm;



    confirm = toupper(confirm);






    if(confirm != 'Y')
    {
        cout << "\nDelete cancelled.\n";


        system("pause");


        return;
    }







    user.isActive = false;






    saveUsers(users);






    cout << "\nUser deleted successfully.\n";



    system("pause");
}
