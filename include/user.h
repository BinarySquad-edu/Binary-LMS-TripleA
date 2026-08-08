#ifndef USER_H
#define USER_H

#include <string>

enum Role
{
    ADMIN = 1,
    PROFESSOR = 2,
    STUDENT = 3
};

struct User
{
    int id;
    std::string firstName;
    std::string lastName;
    std::string idNumber;
    std::string password;
    Role role;
    bool isActive;
};

Role selectRole();

void showUserManagementMenu();
void viewUsers();
void addUser();
void editUser();
void deleteUser();

#endif