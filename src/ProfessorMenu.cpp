#include "../include/ProfessorMenu.h"

#include <iostream>

using namespace std;

void showProfessorMenu()
{
    cout << "\n===== PROFESSOR MENU =====\n";

    cout << "1. View Class Student List\n";
    cout << "2. Add/Edit Grades\n";
    cout << "3. View Top 3 Students\n";
    cout << "4. Log Out\n";
}







// #include "../include/ProfessorMenu.h"
// #include "../include/FileManager.h"


// #include <iostream>
// #include <string>

// using namespace std;


// void showProfessorMenu(
//     const User &currentUser,
//     const vector<CourseClass> &classes,
//     const vector<Course> &courses)
// {
//     int choice;

//     while (true)
//     {
//         system("cls");

//         cout << "\n===== PROFESSOR MENU =====\n";
//         cout << "1. View My Classes\n";
//         cout << "2. Add/Edit Grades (coming soon)\n";
//         cout << "3. View Top 3 Students (coming soon)\n";
//         cout << "4. Log Out\n";

//         cout << "Choice: ";
//         cin >> choice;

//         if (choice == 4)
//         {
//             break;
//         }

//         switch (choice)
//         {
//         case 1:
//             viewProfessorClasses(currentUser, classes, courses);
//             break;

//         case 2:
//         case 3:
//             cout << "Coming soon...\n";
//             break;

//         default:
//             cout << "Invalid choice\n";
//         }

//         system("pause");
//     }
// }


// void viewProfessorClasses(
//     const User &currentUser,
//     const vector<CourseClass> &classes,
//     const vector<Course> &courses)
// {
//     cout << "\n===== MY CLASSES =====\n";

//     bool found = false;

//     for (int i = 0; i < classes.size(); i++)
//     {
//         if (classes[i].professorId != currentUser.id)
//         {
//             continue;
//         }

//         if (!classes[i].isActive)
//         {
//             continue;
//         }

//         found = true;

//         string courseName = "Unknown";
//         int units = 0;

//         for (int j = 0; j < courses.size(); j++)
//         {
//             if (courses[j].courseId == classes[i].courseId &&
//                 courses[j].isActive)
//             {
//                 courseName = courses[j].name;
//                 units = courses[j].units;
//             }
//         }

//         cout << "Class ID: " << classes[i].classId
//              << " | Course: " << courseName
//              << " | Units: " << units << "\n";
//     }

//     if (!found)
//     {
//         cout << "You have no classes assigned yet.\n";
//     }
// }
