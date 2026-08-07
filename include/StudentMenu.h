#ifndef STUDENTMENU_H
#define STUDENTMENU_H

#include <vector>

#include "User.h"
#include "Classes.h"
#include "Course.h"
#include "Enrollment.h"
#include "Grade.h"

void showStudentMenu(
    const User &currentUser,
    const std::vector<CourseClass> &classes,
    const std::vector<Course> &courses,
    std::vector<Enrollment> &enrollments,
    const std::vector<User> &users,
    const std::vector<Grade> &grades);

#endif