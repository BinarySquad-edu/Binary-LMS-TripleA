#include "../include/AdminMenu.h"
#include "../include/GpaRanking.h"
#include "../include/FileManager.h"
#include <iostream>
#include <cstdlib>

using namespace std;


void showAdminMenu(
    vector<User> &users,
    const vector<Enrollment> &enrollments,
    const vector<Grade> &grades,
    const vector<CourseClass> &classes,
    const vector<Course> &courses)

{
    int choice;

    while (true)
    {
        clearScreen();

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

        switch (choice)
        {
        case 1:
            addUser(users);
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

        system("pause");
    }
}

void addUser(vector<User> &users)
{
    User user;

    clearScreen();

    user.id = generateNewUserId(users);

    cout << "\n===== ADD USER =====\n";

    cout << "\nFirst Name : \n";
    cin >> user.firstName;

    cout << "\nLast Name : \n";
    cin >> user.lastName;

    cout << "\nStudent/Professor Number : \n";
    cin >> user.idNumber;

    cout << "\nPassword : \n";
    cin >> user.password;

    int roleChoice;
    cout << "1. Admin\n";
    cout << "2. Professor\n";
    cout << "3. Student\n";
    cout << "Choose Role: ";
    cin >> roleChoice;

    user.role = static_cast<Role>(roleChoice);

    users.push_back(user);

    saveUsers(users);

    cout << "User Added Successfully.\n";
    system("pause");
}

void addCourse(vector<Course> &courses)
{
    Course course;

    course.courseId = generateNewCourseId(courses);

    cout << "\n===== ADD COURSE =====\n";

    cout << "Course Name (no spaces) : ";
    cin >> course.name;

    cout << "Units : ";
    cin >> course.units;

    course.isActive = true;

    courses.push_back(course);

    saveCourses(courses);

    cout << "Course Added Successfully.\n";
}

void addClass(
    vector<CourseClass> &classes,
    const vector<Course> &courses,
    const vector<User> &users)
{
     clearScreen();
     
    cout << "\n===== ADD CLASS =====\n";

    cout << "\nAvailable Courses:\n";
    for (int i = 0; i < courses.size(); i++)
    {
        if (courses[i].isActive)
        {
            cout << courses[i].courseId << ". "
                 << courses[i].name
                 << " (" << courses[i].units << " units)\n";
        }
    }

    if (courses.empty())
    {
        cout << "No courses available. Add a course first.\n";
        return;
    }

    int courseId;
    cout << "\nEnter Course ID : ";
    cin >> courseId;

    if (findCourseIndexById(courses, courseId) == -1)
    {
        cout << "Invalid course ID.\n";
        return;
    }

    cout << "\nAvailable Professors:\n";
    bool anyProfessor = false;

    for (int i = 0; i < users.size(); i++)
    {
        if (users[i].role == PROFESSOR && users[i].isActive)
        {
            anyProfessor = true;

            cout << users[i].id << ". "
                 << users[i].firstName << " "
                 << users[i].lastName << "\n";
        }
    }

    if (!anyProfessor)
    {
        cout << "No professors available. Add a professor first.\n";
        return;
    }

    int professorId;
    cout << "\nEnter Professor ID : ";
    cin >> professorId;

    if (!isProfessor(professorId, users))
    {
        cout << "Invalid professor ID.\n";
        return;
    }

    CourseClass newClass;

    newClass.classId = generateNewClassId(classes);
    newClass.courseId = courseId;
    newClass.professorId = professorId;
    newClass.isActive = true;

    classes.push_back(newClass);

    saveClasses(classes);

    cout << "Class Added Successfully.\n";
}