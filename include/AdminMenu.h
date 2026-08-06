#ifndef ADMINMENU_H
#define ADMINMENU_H

#include <vector>
#include "User.h"
#include "Course.h"
#include "Classes.h"
#include "Enrollment.h"
#include "Grade.h"

void showAdminMenu(
    std::vector<User> &users,
    const std::vector<Enrollment> &enrollments,
    const std::vector<Grade> &grades,
    const std::vector<CourseClass> &classes,
    const std::vector<Course> &courses);

void addUser(std::vector<User>& users);

void manageClasses(
    std::vector<Course> &courses,
    std::vector<CourseClass> &classes,
    const std::vector<User> &users);

void addCourse(std::vector<Course> &courses);

void addClass(
    std::vector<CourseClass> &classes,
    const std::vector<Course> &courses,
    const std::vector<User> &users);

#endif