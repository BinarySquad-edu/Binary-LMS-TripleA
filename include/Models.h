#ifndef MODELS_H
#define MODELS_H

#include <string>

enum Role {
    ADMIN = 1,
    PROFESSOR = 2,
    STUDENT = 3
};

struct User {
    int id;
    std::string firstName;
    std::string lastName;
    std::string password;
    Role role;
    bool isActive;
};

struct Course {
    int courseId;
    std::string name;
    int units;
    bool isActive;
};

struct CourseClass {
    int classId;
    int courseId;
    int professorId;
    bool isActive;
};

struct Enrollment {
    int enrollmentId;
    int classId;
    int studentId;
    bool isActive;
};

struct Grade {
    int gradeId;
    int classId;
    int studentId;
    double score;
};

struct StudentAvg {
    int studentId;
    std::string fullName;
    double avg;
    int totalUnits;
};

#endif
