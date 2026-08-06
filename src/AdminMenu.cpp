#include "../include/AdminMenu.h"
<<<<<<< HEAD
#include "../include/GpaRanking.h"
=======

>>>>>>> parent of f42997e (Day 04 (Admin Panel))
#include <iostream>

using namespace std;

<<<<<<< HEAD
void showAdminMenu(
    vector<User>& users,
    const vector<Enrollment>& enrollments,
    const vector<Grade>& grades,
    const vector<CourseClass>& classes,
    const vector<Course>& courses
)
=======
void showAdminMenu()
>>>>>>> parent of f42997e (Day 04 (Admin Panel))
{
    int choice;

    while (true)
    {
        system("cls");

        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Manage Users\n";
        cout << "2. Manage Classes\n";
        cout << "3. View GPA & Top 3\n";
        cout << "4. Log Out\n";

        cout << "Choice: ";
        cin >> choice;

        if (choice == 4)
        {
            break;
        }

<<<<<<< HEAD
        switch (choice)
        {
        case 1:
            cout << "Manage Users selected\n";
            break;

        case 2:
            cout << "Manage Classes selected\n";
            break;

        case 3:
            showTopStudents(
                users,
                enrollments,
                grades,
                classes,
                courses);
            break;

        default:
            cout << "Invalid choice\n";
        }

=======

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


>>>>>>> parent of f42997e (Day 04 (Admin Panel))
        system("pause");
    }
}