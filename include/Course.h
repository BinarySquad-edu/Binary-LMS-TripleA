#ifndef COURSE_H
#define COURSE_H

#include <string>

struct Course {
    int courseId;
    std::string name;
    int units;
    bool isActive;
};


void showCourseManagementMenu();


#endif
