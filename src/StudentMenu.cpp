#include "../include/StudentMenu.h"
#include "../include/FileManager.h"
#include "../include/GpaRanking.h"

#include <iostream>
#include <iomanip>

using namespace std;

void viewAvailableClasses(
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    const vector<User> &users)
{
    cout << "\n===== AVAILABLE CLASSES =====\n";

    bool found = false;

    for (const CourseClass &courseClass : classes)
    {
        if (!courseClass.isActive)
        {
            continue;
        }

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

        string professorName = "Unknown";

        for (const User &user : users)
        {
            if (user.id == courseClass.professorId &&
                user.role == PROFESSOR &&
                user.isActive)
            {
                professorName =
                    user.firstName + " " + user.lastName;

                break;
            }
        }

        cout << courseClass.classId
             << " | "
             << courseName
             << " | Prof. "
             << professorName
             << " | "
             << units
             << " Cr\n";

        found = true;
    }

    if (!found)
    {
        cout << "No classes are available.\n";
    }
}

void viewMyClasses(
    int studentId,
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    const vector<Enrollment> &enrollments,
    const vector<User> &users)
{
    cout << "\n===== MY CLASSES =====\n";

    bool found = false;

    for (const Enrollment &enrollment : enrollments)
    {
        if (!enrollment.isActive ||
            enrollment.studentId != studentId)
        {
            continue;
        }

        string courseName = "Unknown";
        int units = 0;

        for (const CourseClass &courseClass : classes)
        {
            if (courseClass.classId == enrollment.classId &&
                courseClass.isActive)
            {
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

                break;
            }
        }

        string professorName = "Unknown";

        for (const CourseClass &courseClass : classes)
        {
            if (courseClass.classId == enrollment.classId &&
                courseClass.isActive)
            {
                for (const User &user : users)
                {
                    if (user.id == courseClass.professorId &&
                        user.role == PROFESSOR &&
                        user.isActive)
                    {
                        professorName =
                            user.firstName + " " + user.lastName;

                        break;
                    }
                }

                break;
            }
        }

        cout << "Class ID: "
             << enrollment.classId
             << " | "
             << courseName
             << " | Prof. "
             << professorName
             << " | "
             << units
             << " Cr\n";

        found = true;
    }

    if (!found)
    {
        cout << "You have not registered for any classes.\n";
    }

    int currentUnits =
        calculateStudentRegisteredUnits(
            studentId,
            enrollments,
            classes,
            courses);

    cout << "\nCurrent registered units: "
         << currentUnits
         << "/18\n";
}

void registerForClass(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    vector<Enrollment> &enrollments)
{
    int classId;

    cout << "\n===== COURSE REGISTRATION =====\n";

    int currentUnits =
        calculateStudentRegisteredUnits(
            currentUser.id,
            enrollments,
            classes,
            courses);

    cout << "Current registered units: "
         << currentUnits
         << "/18\n";

    if (currentUnits >= 18)
    {
        cout << "\nYou have already reached 18 units.\n";
        return;
    }

    cout << "\nAvailable Classes:\n";

    bool hasClass = false;

    for (const CourseClass &courseClass : classes)
    {
        if (!courseClass.isActive)
        {
            continue;
        }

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

        cout << courseClass.classId
             << " | "
             << courseName
             << " | "
             << units
             << " Cr\n";

        hasClass = true;
    }

    if (!hasClass)
    {
        cout << "No classes available.\n";
        return;
    }

    cout << "\nEnter Class ID: ";
    cin >> classId;

    int classIndex =
        findClassIndexById(classes, classId);

    if (classIndex == -1)
    {
        cout << "\nInvalid Class ID.\n";
        return;
    }

    if (!classes[classIndex].isActive)
    {
        cout << "\nThis class is not active.\n";
        return;
    }

    int enrollmentIndex =
        findEnrollmentIndexByStudentAndClass(
            enrollments,
            currentUser.id,
            classId);

    if (enrollmentIndex != -1)
    {
        cout << "\nYou have already registered for this class.\n";
        return;
    }

    int courseId = classes[classIndex].courseId;

    int classUnits = 0;

    for (const Course &course : courses)
    {
        if (course.courseId == courseId &&
            course.isActive)
        {
            classUnits = course.units;
            break;
        }
    }

    if (classUnits == 0)
    {
        cout << "\nCourse information not found.\n";
        return;
    }

    if (currentUnits + classUnits > 18)
    {
        cout << "\nRegistration failed.\n";

        cout << "You cannot register for this class.\n";

        cout << "Current units: "
             << currentUnits
             << "\n";

        cout << "Class units: "
             << classUnits
             << "\n";

        cout << "Maximum allowed: 18\n";

        return;
    }

    Enrollment newEnrollment;

    newEnrollment.enrollmentId =
        generateNewEnrollmentId(enrollments);

    newEnrollment.classId = classId;

    newEnrollment.studentId =
        currentUser.id;

    newEnrollment.isActive = true;

    enrollments.push_back(newEnrollment);

    saveEnrollments(enrollments);

    int newTotal =
        currentUnits + classUnits;

    cout << "\nRegistration successful!\n";

    cout << "Current registered units: "
         << newTotal
         << "/18\n";
}

void viewMyGradesAndGPA(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    const vector<Enrollment> &enrollments,
    const vector<Grade> &grades)
{
    cout << "\n===== MY GRADES AND GPA =====\n";

    bool found = false;

    for (const Enrollment &enrollment : enrollments)
    {
        if (!enrollment.isActive ||
            enrollment.studentId != currentUser.id)
        {
            continue;
        }

        string courseName = "Unknown";
        double score = -1;

        for (const CourseClass &courseClass : classes)
        {
            if (courseClass.classId == enrollment.classId)
            {
                for (const Course &course : courses)
                {
                    if (course.courseId == courseClass.courseId)
                    {
                        courseName = course.name;
                        break;
                    }
                }

                break;
            }
        }

        for (const Grade &grade : grades)
        {
            if (grade.studentId == currentUser.id &&
                grade.classId == enrollment.classId &&
                grade.isActive)
            {
                score = grade.score;
                break;
            }
        }

        cout << "\nClass ID: "
             << enrollment.classId;

        cout << "\nCourse: "
             << courseName;

        if (score == -1)
        {
            cout << "\nGrade: Not registered";
        }
        else
        {
            cout << "\nGrade: "
                 << fixed
                 << setprecision(2)
                 << score;
        }

        cout << "\n";

        found = true;
    }

    if (!found)
    {
        cout << "\nYou have no registered classes.\n";
    }

    double gpa =
        calculateStudentGPA(
            currentUser.id,
            enrollments,
            grades,
            classes,
            courses);

    cout << "\nGPA: "
         << fixed
         << setprecision(2)
         << gpa
         << "\n";
}

void showStudentMenu(
    const User &currentUser,
    const vector<CourseClass> &classes,
    const vector<Course> &courses,
    vector<Enrollment> &enrollments,
    const vector<User> &users,
    const vector<Grade> &grades)
{
    int choice;

    while (true)
    {
        clearScreen();

        cout << "\n===== STUDENT MENU =====\n";

        cout << "1. View Available Classes\n";
        cout << "2. Course Registration\n";
        cout << "3. View My Classes\n";
        cout << "4. View My Grades and GPA\n";
        cout << "5. View Top 3 Students\n";
        cout << "6. Log Out\n";

        cout << "Choice: ";

        choice = getValidChoice(1, 6);

        switch (choice)
        {
        case 1:

            clearScreen();

            viewAvailableClasses(
                classes,
                courses,
                users);

            pauseScreen();

            break;

        case 2:

            clearScreen();

            registerForClass(
                currentUser,
                classes,
                courses,
                enrollments);

            pauseScreen();

            break;

        case 3:

            clearScreen();

            viewMyClasses(
                currentUser.id,
                classes,
                courses,
                enrollments,
                users);

            pauseScreen();

            break;

        case 4:

            clearScreen();

            viewMyGradesAndGPA(
                currentUser,
                classes,
                courses,
                enrollments,
                grades);

            pauseScreen();

            break;

        case 5:

            clearScreen();

            showTopStudents(
                users,
                enrollments,
                grades,
                classes,
                courses);

            pauseScreen();

            break;

        case 6:

            return;
        }
    }
}