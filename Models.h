#ifndef MODELS_H
#define MODELS_H

#include <string>

/*
    User roles in the system:
    ADMIN     -> System administrator
    PROFESSOR -> Teacher
    STUDENT   -> Student
*/
enum Role {
    ADMIN = 1,
    PROFESSOR = 2,
    STUDENT = 3
};

/*
    Represents a user of the system.
    A user can be Admin, Professor, or Student.
*/
struct User {
    int id;                     // Unique internal ID
    std::string firstName;      // User first name
    std::string lastName;       // User last name
    std::string idNumber;       // Student number or employee number
    std::string password;       // User password
    Role role;                  // User role
    bool isActive;              // Used for soft delete
};

/*
    Represents a course definition.
    Example: Data Structures, 3 units
*/
struct Course {
    int courseId;               // Unique course ID
    std::string name;           // Course name
    int units;                  // Number of course units
    bool isActive;              // Used for soft delete
};

/*
    Represents an offered class.
    Each class is made from one course and one professor.
    Example: Data Structures by Professor Aftabi
*/
struct CourseClass {
    int classId;                // Unique class ID
    int courseId;               // Related course ID
    int professorId;            // Related professor user ID
    bool isActive;              // Used for soft delete
};

/*
    Represents course registration.
    This struct connects a student to a class.
*/
struct Enrollment {
    int enrollmentId;           // Unique enrollment ID
    int classId;                // Related class ID
    int studentId;              // Related student user ID
    bool isActive;              // Used for soft delete or cancellation
};

/*
    Represents final grade of a student in a class.
    Each student can have only one grade per class.
*/
struct Grade {
    int gradeId;                // Unique grade ID
    int classId;                // Related class ID
    int studentId;              // Related student user ID
    double score;               // Final score, between 0 and 20
};

#endif
