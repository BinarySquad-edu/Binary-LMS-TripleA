#include "../include/Auth.h"

#include <iostream>

using namespace std;


void createDefaultAdminIfNeeded(vector<User>& users)
{
    if (!users.empty())
    {
        return;
    }

    User admin;

    admin.id = 1;
    admin.firstName = "Default";
    admin.lastName = "Admin";
    admin.idNumber = "admin";
    admin.password = "admin123";
    admin.role = ADMIN;
    admin.isActive = true;

    users.push_back(admin);
}


int login(const vector<User>& users)
{
    string idNumber;
    string password;


    cout << "\nEmployee/Student ID: ";
    cin >> idNumber;


    cout << "Password: ";
    cin >> password;


    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].idNumber == idNumber &&
            users[i].password == password &&
            users[i].isActive)
        {
            cout << "\nLogin successful!\n";
            return i;
        }
    }


    cout << "\nInvalid student/employee ID or password.\n";

    return -1;
}