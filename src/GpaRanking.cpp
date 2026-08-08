#include "../include/GpaRanking.h"
#include "../include/FileManager.h"

#include <iostream>
#include <iomanip>

using namespace std;

double calculateStudentGPA(
    int studentId,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses)
{

    double totalScore = 0;

    double totalUnits = 0;

    for (const Enrollment &enrollment : enrollments)
    {

        if (enrollment.studentId != studentId)
            continue;

        if (!enrollment.isActive)
            continue;

        int classId = enrollment.classId;

        double score = -1;

        for (const Grade &grade : grades)
        {

            if (grade.studentId == studentId &&
                grade.classId == classId)
            {

                score = grade.score;

                break;
            }
        }

        // نمره ثبت نشده
        if (score < 0)
            continue;

        int courseId = -1;

        for (const CourseClass &courseClass : classes)
        {

            if (courseClass.classId == classId)
            {

                courseId = courseClass.courseId;

                break;
            }
        }

        if (courseId == -1)
            continue;

        int units = -1;

        for (const Course &course : courses)
        {

            if (course.courseId == courseId)
            {

                units = course.units;

                break;
            }
        }

        if (units <= 0)
            continue;

        totalScore += score * units;

        totalUnits += units;
    }

    if (totalUnits == 0)
        return -1.0;

    return totalScore / totalUnits;
}

vector<User> getTopStudents(
    int count,
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses)
{

    vector<User> students;

    vector<double> gpas;

    for (const User &user : users)
    {

        if (user.role != STUDENT)
            continue;

        if (!user.isActive)
            continue;

        double gpa =
            calculateStudentGPA(
                user.id,
                enrollments,
                grades,
                classes,
                courses);

        // دانشجویی که هنوز معدل ندارد وارد رنکینگ نشود
        if (gpa <= 0)
            continue;

        students.push_back(user);

        gpas.push_back(gpa);
    }

    for (int i = 0; i < gpas.size(); i++)
    {

        for (int j = 0; j < gpas.size() - 1; j++)
        {

            if (gpas[j] < gpas[j + 1])
            {

                double tempGpa = gpas[j];

                gpas[j] = gpas[j + 1];

                gpas[j + 1] = tempGpa;

                User tempUser = students[j];

                students[j] = students[j + 1];

                students[j + 1] = tempUser;
            }
        }
    }

    vector<User> result;

    for (int i = 0;
         i < count && i < students.size();
         i++)
    {

        result.push_back(students[i]);
    }

    return result;
}

void showTopStudents(
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses)
{

    vector<User> topStudents =
        getTopStudents(
            3,
            users,
            enrollments,
            grades,
            classes,
            courses);

    cout << "\n===== TOP 3 STUDENTS =====\n";

    if (topStudents.empty())
    {

        cout << "No GPA data available.\n";

        return;
    }

    int rank = 1;

    for (const User &student : topStudents)
    {

        double gpa =
            calculateStudentGPA(
                student.id,
                enrollments,
                grades,
                classes,
                courses);

        cout << "\nRank: "
             << rank++;

        cout << "\nName: "
             << student.firstName
             << " "
             << student.lastName;

        cout << "\nID Number: "
             << student.idNumber;

        if (gpa < 0.0)
        {
            std::cout << "GPA: No grades registered yet." << std::endl;
        }
        else
        {
            std::cout << "GPA: "
                      << std::fixed
                      << std::setprecision(2)
                      << gpa
                      << std::endl;
        }
    }
}

double calculateUniversityAverage(
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses)
{

    double total = 0;

    int count = 0;

    for (const User &user : users)
    {

        if (user.role != STUDENT)
            continue;

        if (!user.isActive)
            continue;

        double gpa =
            calculateStudentGPA(
                user.id,
                enrollments,
                grades,
                classes,
                courses);

        if (gpa <= 0)
            continue;

        total += gpa;

        count++;
    }

    if (count == 0)
        return 0;

    return total / count;
}

void showGPAReport()
{

    system("cls");

    vector<User> users = loadUsers();

    vector<Enrollment> enrollments = loadEnrollments();

    vector<Grade> grades = loadGrades();

    vector<CourseClass> classes = loadClasses();

    vector<Course> courses = loadCourses();

    cout << "\n===== GPA REPORT =====\n";

    if (users.empty())
    {

        cout << "No users found.\n";

        system("pause");

        return;
    }

    double average =
        calculateUniversityAverage(
            users,
            enrollments,
            grades,
            classes,
            courses);

    cout << "\nUniversity Average GPA: "
         << fixed
         << setprecision(2)
         << average
         << endl;

    showTopStudents(
        users,
        enrollments,
        grades,
        classes,
        courses);

    system("pause");
}