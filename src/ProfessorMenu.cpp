#include "../include/ProfessorMenu.h"
#include "../include/FileManager.h"
#include "../include/GpaRanking.h"

#include <iostream>
#include <iomanip>

using namespace std;



void viewMyClasses(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Course> &courses)
{
    cout << "\n===== MY CLASSES =====\n";

    bool found = false;

    for (const CourseClass &courseClass : classes)
    {
        if (!courseClass.isActive)
            continue;

        if (courseClass.professorId != currentUser.id)
            continue;

        found = true;

        string courseName = "Unknown";
        int units = 0;

        for (const Course &course : courses)
        {
            if (course.courseId == courseClass.courseId &&
                course.isActive)
            {
                courseName = course.name;
                units = course.units;
                break;
            }
        }

        cout << "Class ID: " << courseClass.classId
             << " | Course: " << courseName
             << " | Units: " << units << "\n";
    }

    if (!found)
    {
        cout << "You have no classes assigned yet.\n";
    }
}


void viewClassStudentList(
    const User &currentUser,
    int classId,
    const vector<CourseClass> &classes,
    const vector<Enrollment> &enrollments,
    const vector<User> &users,
    const vector<Grade> &grades)
{
    if (!isProfessorOfClass(currentUser.id, classId, classes))
    {
        cout << "\nYou are not the professor of this class.\n";
        return;
    }

    cout << "\n===== CLASS STUDENT LIST =====\n";

    bool found = false;

    for (const Enrollment &enrollment : enrollments)
    {
        if (!enrollment.isActive ||
            enrollment.classId != classId)
        {
            continue;
        }

        found = true;

        string studentName = "Unknown Student";

        for (const User &user : users)
        {
            if (user.id == enrollment.studentId &&
                user.isActive)
            {
                studentName =
                    user.firstName + " " + user.lastName;

                break;
            }
        }

        double score = -1;

        for (const Grade &grade : grades)
        {
            if (grade.studentId == enrollment.studentId &&
                grade.classId == classId &&
                grade.isActive)
            {
                score = grade.score;
                break;
            }
        }

        cout << "Student ID: "
             << enrollment.studentId
             << " | Name: "
             << studentName;

        if (score == -1)
        {
            cout << " | Grade: Not registered\n";
        }
        else
        {
            cout << " | Grade: "
                 << fixed
                 << setprecision(2)
                 << score
                 << "\n";
        }
    }

    if (!found)
    {
        cout << "No students are enrolled in this class yet.\n";
    }
}

void enterGrade(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Enrollment> &enrollments,
    const vector<User> &users,
    vector<Grade> &grades)
{
    int classId;
    int studentId;
    double score;

    cout << "\nEnter Class ID: ";
    cin >> classId;

    if (!isProfessorOfClass(
            currentUser.id,
            classId,
            classes))
    {
        cout << "You are not the professor of this class.\n";
        return;
    }

    cout << "Enter Student ID: ";
    cin >> studentId;

    if (findEnrollmentIndexByStudentAndClass(
            enrollments,
            studentId,
            classId) == -1)
    {
        cout << "This student is not enrolled in this class.\n";
        return;
    }

    bool studentExists = false;

    for (const User &user : users)
    {
        if (user.id == studentId &&
            user.role == STUDENT &&
            user.isActive)
        {
            studentExists = true;
            break;
        }
    }

    if (!studentExists)
    {
        cout << "Student not found.\n";
        return;
    }

    while (true)
    {
        cout << "Enter Grade (0 - 20): ";
        cin >> score;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid grade. Try again.\n";
            continue;
        }

        if (score < 0 || score > 20)
        {
            cout << "Grade must be between 0 and 20.\n";
            continue;
        }

        break;
    }

    bool alreadyExists =
        findGradeIndexByStudentAndClass(
            grades,
            studentId,
            classId) != -1;

    addOrUpdateGrade(
        grades,
        classId,
        studentId,
        score);

    saveGrades(grades);

    if (alreadyExists)
    {
        cout << "\nGrade updated successfully.\n";
    }
    else
    {
        cout << "\nGrade added successfully.\n";
    }
}

void showProfessorMenu(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    const vector<Enrollment> &enrollments,
    vector<Grade> &grades,
    const vector<User> &users)
{
    int choice;

    while (true)
    {
        clearScreen();

        cout << "\n===== PROFESSOR MENU =====\n";
        cout << "1. View My Classes\n";
        cout << "2. View Class Student List\n";
        cout << "3. Add/Edit Final Grades\n";
        cout << "4. View Top 3 Students\n";
        cout << "5. Log Out\n";

        cout << "Choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "\nInvalid choice.\n";
            pauseScreen();

            continue;
        }

        switch (choice)
        {
        case 1:

            clearScreen();

            viewMyClasses(
                currentUser,
                classes,
                courses);

            pauseScreen();

            break;

        case 2:
        {
            clearScreen();

            viewMyClasses(
                currentUser,
                classes,
                courses);

            int classId;

            cout << "\nEnter Class ID: ";
            cin >> classId;

            clearScreen();

            viewClassStudentList(
                currentUser,
                classId,
                classes,
                enrollments,
                users,
                grades);

            pauseScreen();

            break;
        }

        case 3:

            clearScreen();

            viewMyClasses(
                currentUser,
                classes,
                courses);

            enterGrade(
                currentUser,
                classes,
                enrollments,
                users,
                grades);

            pauseScreen();

            break;

        case 4:

            clearScreen();

            showTopStudents(
                users,
                enrollments,
                grades,
                classes,
                courses);

            pauseScreen();

            break;

        case 5:

            return;

        default:

            cout << "\nInvalid choice. Choose 1 to 5.\n";

            pauseScreen();
        }
    }
}