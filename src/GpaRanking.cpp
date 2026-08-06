#include "../include/GpaRanking.h"
#include <iostream>
#include <iomanip>

double calculateStudentGPA(int studentId,
                           const std::vector<Enrollment> &enrollments,
                           const std::vector<Grade> &grades,
                           const std::vector<CourseClass> &classes,
                           const std::vector<Course> &courses)
{

    double weightSum = 0.0;
    double totalUnits = 0.0;

    for (int i = 0; i < enrollments.size(); i++)
    {

        if (enrollments[i].studentId != studentId)
        {
            continue;
        }
        if (enrollments[i].isActive == false)
        {
            continue;
        }
        int classId = enrollments[i].classId;

        double gradeScore = -1.0;
        for (int j = 0; j < grades.size(); j++)
        {
            if (grades[j].studentId == studentId && grades[j].classId == classId)
            {
                gradeScore = grades[j].score;
            }
        }
        if (gradeScore == -1.0)
        {
            continue;
        }

        int courseId = -1;
        for (int j = 0; j < classes.size(); j++)
        {
            if (classes[j].classId == classId)
            {
                courseId = classes[j].courseId;
            }
        }
        if (courseId == -1)
        {
            continue;
        }
        int units = -1;
        for (int j = 0; j < courses.size(); j++)
        {
            if (courses[j].courseId == courseId)
            {
                units = courses[j].units;
            }
        }

        if (units == -1)
        {
            continue;
        }

        weightSum = weightSum + (gradeScore * units);
        totalUnits = totalUnits + units;
    }

    if (totalUnits == 0.0)
    {
        return 0.0;
    }

    return weightSum / totalUnits;
}

std::vector<User> TopStudents(int topN,
                              const std::vector<User> &users,
                              const std::vector<Enrollment> &enrollments,
                              const std::vector<Grade> &grades,
                              const std::vector<CourseClass> &classes,
                              const std::vector<Course> &courses)
{

    std::vector<User> studentList;
    std::vector<double> gpaList;

    for (int i = 0; i < users.size(); i++)
    {
        if ((users[i].role != STUDENT) || users[i].isActive == false)
        {
            continue;
        }

        double gpa = calculateStudentGPA(users[i].id, enrollments, grades, classes, courses);

        studentList.push_back(users[i]);
        gpaList.push_back(gpa);
    }

    int total = studentList.size();
    for (int i = 0; i < total; i++)
    {
        for (int j = 0; j < total - 1; j++)
        {
            if (gpaList[j] < gpaList[j + 1])
            {

                double tempGpa = gpaList[j];
                gpaList[j] = gpaList[j + 1];
                gpaList[j + 1] = tempGpa;

                User tempUser = studentList[j];
                studentList[j] = studentList[j + 1];
                studentList[j + 1] = tempUser;
            }
        }
    }
    std::vector<User> result;
    for (int i = 0; i < topN && i < total; i++)
    {
        result.push_back(studentList[i]);
    }

    return result;
}

void showTopStudents(
    const std::vector<User> &users,
    const std::vector<Enrollment> &enrollments,
    const std::vector<Grade> &grades,
    const std::vector<CourseClass> &classes,
    const std::vector<Course> &courses)
{
    std::vector<User> topStudents = TopStudents(
        3,
        users,
        enrollments,
        grades,
        classes,
        courses);

    std::cout << "\n----- TOP 3 STUDENTS -----\n";

    for (int i = 0; i < topStudents.size(); i++)
    {
        double gpa = calculateStudentGPA(
            topStudents[i].id,
            enrollments,
            grades,
            classes,
            courses);

        std::cout << "\nRank: " << i + 1 << std::endl;
        std::cout << "Name: "
                  << topStudents[i].firstName << " "
                  << topStudents[i].lastName << std::endl;

                  std::cout << "GPA: " 
                  << std::fixed 
                  << std::setprecision(2) 
                  << gpa << std::endl;
    }
}