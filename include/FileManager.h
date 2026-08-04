#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include <string>
#include <vector>

#include "User.h"
#include "Course.h"
#include "Classes.h"
#include "Enrollment.h"
#include "Grade.h"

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

#endif
