#ifndef PROFESSORMENU_H
#define PROFESSORMENU_H

#include <vector>
#include "User.h"
#include "Course.h"
#include "Classes.h"

void showProfessorMenu(
    const User &currentUser,
    const std::vector<CourseClass> &classes,
    const std::vector<Course> &courses);

void viewProfessorClasses(
    const User &currentUser,
    const std::vector<CourseClass> &classes,
    const std::vector<Course> &courses);

#endif
