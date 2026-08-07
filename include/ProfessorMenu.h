#ifndef PROFESSORMENU_H
#define PROFESSORMENU_H

#include <vector>

#include "User.h"
#include "Classes.h"
#include "Course.h"
#include "Enrollment.h"
#include "Grade.h"

void showProfessorMenu(
    const User& currentUser,
    const std::vector<CourseClass>& classes,
    const std::vector<Course>& courses,
    const std::vector<Enrollment>& enrollments,
    std::vector<Grade>& grades,
    const std::vector<User>& users
);

#endif