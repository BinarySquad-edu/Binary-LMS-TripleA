#ifndef GPA_RANKING_H
#define GPA_RANKING_H


#include "User.h"
#include "Enrollment.h"
#include "Grade.h"
#include "Classes.h"
#include "Course.h"

#include <vector>


using namespace std;



double calculateStudentGPA(
    int studentId,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses
);



vector<User> getTopStudents(
    int count,
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses
);



void showTopStudents(
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses
);



double calculateUniversityAverage(
    vector<User> users,
    vector<Enrollment> enrollments,
    vector<Grade> grades,
    vector<CourseClass> classes,
    vector<Course> courses
);



void showGPAReport();



#endif