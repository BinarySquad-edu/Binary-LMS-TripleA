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
#include "Utils.h"
#include "InputHandler.h"

#include "AdminMenu.h"
#include "ProfessorMenu.h"
#include "StudentMenu.h"

std::vector<std::string> splitLine(
    const std::string& line,
    char delimiter
);

bool isSkippableLine(const std::string& line);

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

int generateNewEnrollmentId(
    const std::vector<Enrollment>& enrollments
);

int generateNewGradeId(const std::vector<Grade>& grades);

User* findUserById(
    std::vector<User>& users,
    int id
);

User* findUserByIdNumber(
    std::vector<User>& users,
    const std::string& idNumber
);

Course* findCourseById(
    std::vector<Course>& courses,
    int courseId
);

CourseClass* findClassById(
    std::vector<CourseClass>& classes,
    int classId
);

Enrollment* findEnrollmentById(
    std::vector<Enrollment>& enrollments,
    int enrollmentId
);

Grade* findGradeById(
    std::vector<Grade>& grades,
    int gradeId
);

Grade* findGradeByStudentAndClass(
    std::vector<Grade>& grades,
    int studentId,
    int classId
);

void initializeDefaultFiles();

// ============================================================
// Helper and business-logic functions - Day 4 ta 8
// ============================================================

int findUserIndexById(
    const std::vector<User>& users,
    int id
);

int findCourseIndexById(
    const std::vector<Course>& courses,
    int courseId
);

int findClassIndexById(
    const std::vector<CourseClass>& classes,
    int classId
);

int findEnrollmentIndexByStudentAndClass(
    const std::vector<Enrollment>& enrollments,
    int studentId,
    int classId
);

int findGradeIndexByStudentAndClass(
    const std::vector<Grade>& grades,
    int studentId,
    int classId
);

bool isProfessor(
    int userId,
    const std::vector<User>& users
);

bool isStudent(
    int userId,
    const std::vector<User>& users
);

bool isProfessorOfClass(
    int professorId,
    int classId,
    const std::vector<CourseClass>& classes
);

bool canDeleteProfessor(
    int professorId,
    const std::vector<CourseClass>& classes
);

bool canDeleteAdmin(int userId);

void deleteStudentData(
    int studentId,
    std::vector<User>& users,
    std::vector<Enrollment>& enrollments,
    std::vector<Grade>& grades
);

int calculateStudentRegisteredUnits(
    int studentId,
    const std::vector<Enrollment>& enrollments,
    const std::vector<CourseClass>& classes,
    const std::vector<Course>& courses
);

void addOrUpdateGrade(
    std::vector<Grade>& grades,
    int classId,
    int studentId,
    double score
);

#endif

/*

splitLine: Splits a line using a delimiter.

isSkippableLine: Checks whether a line should be skipped
(empty or a comment starting with //).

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

findUserByIdNumber: Finds an active user by ID number.

findCourseById: Finds an active course by ID.

findClassById: Finds an active class by ID.

findEnrollmentById: Finds an active enrollment by ID.

findGradeById: Finds a grade by ID.

findGradeByStudentAndClass: Finds a student's grade in a class.

initializeDefaultFiles: Creates default files and admin user.


Helper and business-logic functions - Day 4 ta 8

findUserIndexById: Finds the index of an active user by ID.

findCourseIndexById: Finds the index of an active course by ID.

findClassIndexById: Finds the index of an active class by ID.

findEnrollmentIndexByStudentAndClass:
Finds the index of a student's active enrollment in a class.

findGradeIndexByStudentAndClass:
Finds the index of a student's grade in a class.

isProfessor: Checks whether an active user is a professor.

isStudent: Checks whether an active user is a student.

isProfessorOfClass:
Checks whether a professor is assigned to a specific class.

canDeleteProfessor:
Checks whether a professor has no active assigned classes and can be deleted.

canDeleteAdmin:
Checks whether a user is not the protected default admin.

deleteStudentData:
Soft-deletes a student and the student's enrollments,
then removes the student's grades.

calculateStudentRegisteredUnits:
Calculates the total units of a student's active enrollments.

addOrUpdateGrade:
Adds a new grade or updates the student's existing grade in a class.
Scores must be between 0 and 20.
*/
