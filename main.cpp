#include <iostream>
#include <vector>
#include "include/FileManager.h"

//g++ main.cpp src/AdminMenu.cpp src/Auth.cpp src/Classes.cpp src/Course.cpp src/Enrollment.cpp src/FileManager.cpp src/Grade.cpp src/ProfessorMenu.cpp src/StudentMenu.cpp src/User.cpp src/Utils.cpp src/InputHandler.cpp -Iinclude -o BinaryLMS.exe

//.\BinaryLMS.exe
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

        choice = getValidChoice(1, 2);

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
                vector<Course> courses = loadCourses();
                vector<CourseClass> classes = loadClasses();
                vector<Enrollment> enrollments = loadEnrollments();
                vector<Grade> grades = loadGrades();

                showProfessorMenu(
                    currentUser,
                    classes,
                    courses,
                    enrollments,
                    grades,
                    users);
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