#include "../include/User.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

#include <iostream>
#include <vector>
#include <string>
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
        cout << "\nSelect Role:\n";
        cout << "1. Admin\n";
        cout << "2. Professor\n";
        cout << "3. Student\n";
        cout << "Choice: ";


        int roleChoice = getValidChoice(1,3);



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


    while(true)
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
            return;
        }



        switch(choice)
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
        }
    }
}


void viewUsers()
{
    system("cls");


    vector<User> users = loadUsers();



    cout << "\n===== USERS =====\n\n";



    for(const User& user : users)
    {
        if(!user.isActive)
            continue;



        cout << "ID: "
             << user.id
             << endl;



        cout << "Name: "
             << user.firstName
             << " "
             << user.lastName
             << endl;



        cout << "ID Number: "
             << user.idNumber
             << endl;



        cout << "Role: ";


        if(user.role == ADMIN)
            cout << "Admin";

        else if(user.role == PROFESSOR)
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



    cout << "\n===== ADD USER =====\n";



    newUser.role = selectRole();



    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    string input;



    // First Name

    while(true)
    {
        cout << "\nFirst Name: ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "First name cannot be empty. Try again.\n";
            continue;
        }


        newUser.firstName = input;
        break;
    }






    // Last Name

    while(true)
    {
        cout << "Last Name: ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "Last name cannot be empty. Try again.\n";
            continue;
        }


        newUser.lastName = input;
        break;
    }







    // ID Number

    while(true)
    {
        cout << "ID Number: ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "ID Number cannot be empty. Try again.\n";
            continue;
        }



        if(newUser.role != ADMIN)
        {
            bool isNumeric = true;

            for(char ch : input)
            {
                if(!isdigit((unsigned char)ch))
                {
                    isNumeric = false;
                    break;
                }
            }



            if(!isNumeric)
            {
                cout << "ID Number must contain digits only. Try again.\n";
                continue;
            }



            if(newUser.role == STUDENT && input.length() != 10)
            {
                cout << "Student ID Number must be exactly 10 digits. Try again.\n";
                continue;
            }



            if(newUser.role == PROFESSOR && input.length() != 8)
            {
                cout << "Professor ID Number must be exactly 8 digits. Try again.\n";
                continue;
            }
        }



        bool exists = false;


        for(const User& user : users)
        {
            if(user.idNumber == input)
            {
                exists = true;
                break;
            }
        }



        if(exists)
        {
            cout << "ID Number already exists. Try again.\n";
            continue;
        }



        newUser.idNumber = input;
        break;
    }








    // Password

    while(true)
    {
        cout << "Password: ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "Password cannot be empty. Try again.\n";
            continue;
        }



        newUser.password = input;
        break;
    }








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




    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    string input;






    // First Name

    cout << "\nCurrent First Name: "
         << user.firstName;


    while(true)
    {
        cout << "\nNew First Name (Enter = Keep): ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
            break;



        user.firstName = input;

        break;
    }







    // Last Name

    cout << "\nCurrent Last Name: "
         << user.lastName;


    while(true)
    {
        cout << "\nNew Last Name (Enter = Keep): ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
            break;



        user.lastName = input;

        break;
    }







    // ID Number

    cout << "\nCurrent ID Number: "
         << user.idNumber;



    while(true)
    {
        cout << "\nNew ID Number (Enter = Keep): ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
            break;




        bool exists = false;



        for(const User& other : users)
        {
            if(other.idNumber == input &&
               other.id != user.id)
            {
                exists = true;
                break;
            }
        }





        if(exists)
        {
            cout << "ID Number already exists. Try again.\n";
            continue;
        }




        user.idNumber = input;

        break;
    }








    // Password

    cout << "\nCurrent Password: "
         << user.password;



    while(true)
    {
        cout << "\nNew Password (Enter = Keep): ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
            break;



        user.password = input;

        break;
    }










    // Role Change

    if(user.id == 1 && user.role == ADMIN)
    {
        cout << "\nMain admin role cannot be changed.\n";
    }
    else
    {

        string roleInput;



        cout << "\nChange Role? (Y/N): ";


        getline(cin,roleInput);




        if(isBack(roleInput))
        {
            cout << "\nEdit cancelled.\n";
            system("pause");
            return;
        }




        if(!roleInput.empty())
        {
            char answer = toupper(roleInput[0]);



            if(answer == 'Y')
            {
                cout << "\n1. Admin\n";
                cout << "2. Professor\n";
                cout << "3. Student\n";


                cout << "Choice: ";


                int roleChoice = getValidChoice(1,3);



                if(roleChoice == 1)
                    user.role = ADMIN;


                else if(roleChoice == 2)
                    user.role = PROFESSOR;


                else if(roleChoice == 3)
                    user.role = STUDENT;

            }
        }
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





    bool hasUser = false;



    for(const User& user : users)
    {
        if(!user.isActive)
            continue;



        hasUser = true;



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






    if(!hasUser)
    {
        cout << "\nNo active users available.\n";

        system("pause");

        return;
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

    if(user.id == 1 && user.role == ADMIN)
    {
        cout << "\nMain admin cannot be deleted.\n";


        system("pause");


        return;
    }









    string confirm;





    while(true)
    {
        cout << "\nAre you sure you want to delete "
             << user.firstName
             << " "
             << user.lastName
             << "? (Y/N): ";



        getline(cin,confirm);





        if(isBack(confirm))
        {
            cout << "\nDelete cancelled.\n";


            system("pause");


            return;
        }






        if(confirm.empty())
        {
            cout << "Input cannot be empty. Try again.\n";

            continue;
        }






        char answer = toupper(confirm[0]);





        if(answer == 'Y')
        {
            user.isActive = false;


            saveUsers(users);



            cout << "\nUser deleted successfully.\n";


            system("pause");


            return;
        }






        if(answer == 'N')
        {
            cout << "\nDelete cancelled.\n";


            system("pause");


            return;
        }






        cout << "Invalid input. Enter Y or N.\n";
    }
}