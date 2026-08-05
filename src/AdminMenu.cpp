#include "../include/AdminMenu.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"
#include <limits>

#include <iostream>

using namespace std;

void showUserManagementMenu();
void viewUsers();
void addUser();
void editUser();
void deleteUser();
Role selectRole();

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
        choice = getValidChoice(1,4);


        if(choice == 4)
        {
            break;
        }


        switch(choice)
        {
            case 1:
                showUserManagementMenu();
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

void addUser()
{
    system("cls");

    vector<User> users = loadUsers();

    User newUser;

    newUser.role = selectRole();

    cout << "\nFirst Name: ";
    cin >> newUser.firstName;

    cout << "Last Name: ";
    cin >> newUser.lastName;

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

    for (const User& user : users)
    {
        if (!user.isActive)
            continue;

        cout << "ID: " << user.id
            << " | "
            << user.firstName << " "
            << user.lastName;

        cout << " | ";

        if (user.role == ADMIN)
            cout << "Admin";
        else if (user.role == PROFESSOR)
            cout << "Professor";
        else
            cout << "Student";

        cout << endl;
    }

    cout << "\n===== INACTIVE USERS =====\n\n";

    for (const User& user : users)
    {
        if (user.isActive)
            continue;

        cout << "ID: " << user.id
            << " | "
            << user.firstName << " "
            << user.lastName
            << " | ";

        if (user.role == ADMIN)
            cout << "Admin";
        else if (user.role == PROFESSOR)
            cout << "Professor";
        else
            cout << "Student";

        cout << endl;
    }


    int id;

    cout << "\nEnter User ID to edit: ";
    cin >> id;


    int index = -1;

    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].id == id)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        cout << "\nUser not found.\n";
        system("pause");
        return;
    }

    User& user = users[index];

    if (!user.isActive)
    {
        char answer;

        do
        {
            cout << "\nThis user is inactive.\n";
            cout << "Do you want to activate this user? (Y/N): ";
            cin >> answer;
            answer = toupper(answer);

            if (answer != 'Y' && answer != 'N')
                cout << "Please enter only Y or N.\n";

        } while (answer != 'Y' && answer != 'N');

        if (answer == 'Y')
        {
            user.isActive = true;
            saveUsers(users);

            cout << "\nUser activated successfully.\n";
        }
        else
        {
            cout << "\nOperation cancelled.\n";
        }

        system("pause");
        return;
    }


    cin.ignore(numeric_limits<streamsize>::max(), '\n');


    string input;


    cout << "\n===== EDIT USER =====\n";


    cout << "\nCurrent First Name: "
        << user.firstName;

    cout << "\nNew First Name (Enter = Keep): ";
    getline(cin, input);

    if (!input.empty())
        user.firstName = input;



    cout << "\nCurrent Last Name: "
        << user.lastName;

    cout << "\nNew Last Name (Enter = Keep): ";
    getline(cin, input);

    if (!input.empty())
        user.lastName = input;



    cout << "\nCurrent ID Number: "
        << user.idNumber;

    cout << "\nNew ID Number (Enter = Keep): ";
    getline(cin, input);


    if (!input.empty())
    {
        bool exists = false;


        for (const User& u : users)
        {
            if (u.idNumber == input && u.id != user.id)
            {
                exists = true;
                break;
            }
        }


        if (exists)
        {
            cout << "\nID Number already exists.\n";
            system("pause");
            return;
        }


        user.idNumber = input;
    }



    cout << "\nCurrent Password: "
        << user.password;

    cout << "\nNew Password (Enter = Keep): ";
    getline(cin, input);


    if (!input.empty())
        user.password = input;



    cout << "\nCurrent Role: ";

    if (user.role == ADMIN)
        cout << "Admin";
    else if (user.role == PROFESSOR)
        cout << "Professor";
    else
        cout << "Student";



    cout << "\n\nChange Role?\n";
    cout << "1. Admin\n";
    cout << "2. Professor\n";
    cout << "3. Student\n";
    cout << "4. Keep Current\n";


    int roleChoice;

    cout << "Choice: ";
    roleChoice = getValidChoice(1,4);



    switch(roleChoice)
    {
        case 1:
            user.role = ADMIN;
            break;

        case 2:
            user.role = PROFESSOR;
            break;

        case 3:
            user.role = STUDENT;
            break;

        case 4:
            break;
    }



    saveUsers(users);


    cout << "\nUser updated successfully.\n";

    system("pause");
}

void deleteUser()
{
    system("cls");

    vector<User> users = loadUsers();
    vector<Enrollment> enrollments = loadEnrollments();
    vector<Grade> grades = loadGrades();
    vector<CourseClass> classes = loadClasses();


    cout << "\n===== DELETE USER =====\n";

    int userId;

    cout << "Enter User ID to delete: ";
    userId = getValidChoice(1, 100000);


    int index = -1;


    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].id == userId && users[i].isActive)
        {
            index = i;
            break;
        }
    }


    if (index == -1)
    {
        cout << "\nUser not found.\n";
        system("pause");
        return;
    }


    User& user = users[index];

    // Show user information
    cout << "\n===== USER INFORMATION =====\n";
    cout << "ID: " << user.id << endl;
    cout << "Name: " << user.firstName << " " << user.lastName << endl;
    cout << "Username: " << user.idNumber << endl;

    cout << "Role: ";
    switch (user.role)
    {
    case ADMIN:
        cout << "Admin";
        break;
    case PROFESSOR:
        cout << "Professor";
        break;
    case STUDENT:
        cout << "Student";
        break;
    }
    cout << endl;

    // Confirmation
    char confirm;

    do
    {
        cout << "\nAre you sure you want to delete this user? (Y/N): ";
        cin >> confirm;
        confirm = toupper(confirm);

        if (confirm != 'Y' && confirm != 'N')
        {
            cout << "Please enter only Y or N.\n";
        }

    } while (confirm != 'Y' && confirm != 'N');

    if (confirm == 'N')
    {
        cout << "\nDelete operation cancelled.\n";
        system("pause");
        return;
    }

    // جلوگیری از حذف ادمین اصلی
    if (user.role == ADMIN)
    {
        if (!canDeleteAdmin(user.id))
        {
            cout << "\nDefault admin cannot be deleted.\n";
            system("pause");
            return;
        }
    }


    // حذف دانشجو
    if (user.role == STUDENT)
    {
        deleteStudentData(
            user.id,
            users,
            enrollments,
            grades
        );

        saveUsers(users);
        saveEnrollments(enrollments);
        saveGrades(grades);

        cout << "\nStudent deleted successfully.\n";
    }


    // حذف استاد
    else if (user.role == PROFESSOR)
    {
        if (!canDeleteProfessor(user.id, classes))
        {
            cout << "\nCannot delete professor.\n";
            cout << "Professor has active classes.\n";

            system("pause");
            return;
        }


        user.isActive = false;

        saveUsers(users);

        cout << "\nProfessor deleted successfully.\n";
    }


    // حذف ادمین عادی
    else if (user.role == ADMIN)
    {
        user.isActive = false;

        saveUsers(users);

        cout << "\nAdmin deleted successfully.\n";
    }


    system("pause");
}
