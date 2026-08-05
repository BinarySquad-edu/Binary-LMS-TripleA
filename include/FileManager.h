#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>

#include "User.h"
#include "Course.h"
#include "Classes.h"
#include "Enrollment.h"
#include "Grade.h"
#include "Auth.h"
#include "AdminMenu.h"
#include "ProfessorMenu.h"
#include "StudentMenu.h"
#include "Utils.h"


std::vector<std::string> splitLine(const std::string& line, char delimiter);

std::vector<User> loadUsers();
std::vector<Course> loadCourses();
std::vector<CourseClass> loadClasses();
std::vector<Enrollment> loadEnrollments();
std::vector<Grade> loadGrades();

void saveUsers(const std::vector<User>& users);
void saveCourses(const std::vector<Course>& courses);
void saveClasses(const std::vector<CourseClass>& classes);
void saveEnrollments(const std::vector<Enrollment>& enrollments);
void saveGrades(const std::vector<Grade>& grades);

int generateNewUserId(const std::vector<User>& users);
int generateNewCourseId(const std::vector<Course>& courses);
int generateNewClassId(const std::vector<CourseClass>& classes);
int generateNewEnrollmentId(const std::vector<Enrollment>& enrollments);
int generateNewGradeId(const std::vector<Grade>& grades);

User* findUserById(std::vector<User>& users, int id);
Course* findCourseById(std::vector<Course>& courses, int courseId);
CourseClass* findClassById(std::vector<CourseClass>& classes, int classId);
Enrollment* findEnrollmentById(std::vector<Enrollment>& enrollments, int enrollmentId);
Grade* findGradeById(std::vector<Grade>& grades, int gradeId);

User* findUserByIdNumber(std::vector<User>& users, const std::string& idNumber);
Grade* findGradeByStudentAndClass(std::vector<Grade>& grades, int studentId, int classId);

void initializeDefaultFiles();

bool isSkippableLine(const std::string& line);

#endif

/* 

splitLine: Splits a line using a delimiter.

loadUsers: Loads users from the users file.

loadCourses: Loads courses from the courses file.

loadClasses: Loads classes from the classes file.

loadEnrollments: Loads enrollments from the enrollments file.

loadGrades: Loads grades from the grades file.

saveUsers: Saves users to the users file.

saveCourses: Saves courses to the courses file.

saveClasses: Saves classes to the classes file.

saveEnrollments: Saves enrollments to the enrollments file.

saveGrades: Saves grades to the grades file.

generateNewUserId: Generates a new unique user ID.

generateNewCourseId: Generates a new unique course ID.

generateNewClassId: Generates a new unique class ID.

generateNewEnrollmentId: Generates a new unique enrollment ID.

generateNewGradeId: Generates a new unique grade ID.

findUserById: Finds an active user by ID.

findCourseById: Finds an active course by ID.

findClassById: Finds an active class by ID.

findEnrollmentById: Finds an active enrollment by ID.

findGradeById: Finds a grade by ID.

findUserByIdNumber: Finds an active user by ID number.

findGradeByStudentAndClass: Finds a student’s grade in a class.

initializeDefaultFiles: Creates default files and admin user.

isSkippableLine: Checks whether a line should be skipped (empty or a comment starting with //).

*/