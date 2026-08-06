#ifndef GPA_RANKING_H
#define GPA_RANKING_H

#include <vector>
#include "User.h"
#include "Course.h"
#include "Classes.h"
#include "Enrollment.h"
#include "Grade.h"

double calculateStudentGPA(int studentId,
                              const std::vector<Enrollment> &enrollments,
                              const std::vector<Grade> &grades,
                              const std::vector<CourseClass> &classes,
                              const std::vector<Course> &courses);

std::vector<User> TopStudents(int topN,
                              const std::vector<User> &users,
                              const std::vector<Enrollment> &Enrollments,
                              const std::vector<Grade> &Grades,
                              const std::vector<CourseClass> &classes,
                              const std::vector<Course> &courses);

void showTopStudents(
                              const std::vector<User> &users,
                              const std::vector<Enrollment> &enrollments,
                              const std::vector<Grade> &grades,
                              const std::vector<CourseClass> &classes,
                              const std::vector<Course> &courses);

#endif