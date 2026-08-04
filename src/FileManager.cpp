#include "../include/FileManager.h"

#include <fstream>
#include <sstream>

const std::string USERS_FILE = "data/users.txt";
const std::string COURSES_FILE = "data/courses.txt";
const std::string CLASSES_FILE = "data/classes.txt";
const std::string ENROLLMENTS_FILE = "data/enrollments.txt";
const std::string GRADES_FILE = "data/grades.txt";

std::vector<std::string> splitLine(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::stringstream ss(line);
    std::string item;

    while (std::getline(ss, item, delimiter)) {
        parts.push_back(item);
    }

    return parts;
}

bool isSkippableLine(const std::string& line) {
    if (line.empty()) {
        return true;
    }

    if (line.size() >= 2 && line[0] == '/' && line[1] == '/') {
        return true;
    }

    return false;
}

std::vector<User> loadUsers() {
    std::vector<User> users;
    std::ifstream file(USERS_FILE);
    std::string line;

    while (std::getline(file, line)) {
        
        if (isSkippableLine(line)) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() != 7) {
            continue;
        }

        User user;
        user.id = std::stoi(parts[0]);
        user.firstName = parts[1];
        user.lastName = parts[2];
        user.idNumber = parts[3];
        user.password = parts[4];
        user.role = static_cast<Role>(std::stoi(parts[5]));
        user.isActive = std::stoi(parts[6]) == 1;

        users.push_back(user);
    }

    return users;
}

std::vector<Course> loadCourses() {
    std::vector<Course> courses;
    std::ifstream file(COURSES_FILE);
    std::string line;

    while (std::getline(file, line)) {
        if (isSkippableLine(line)) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() != 4) {
            continue;
        }

        Course course;
        course.courseId = std::stoi(parts[0]);
        course.name = parts[1];
        course.units = std::stoi(parts[2]);
        course.isActive = std::stoi(parts[3]) == 1;

        courses.push_back(course);
    }

    return courses;
}

std::vector<CourseClass> loadClasses() {
    std::vector<CourseClass> classes;
    std::ifstream file(CLASSES_FILE);
    std::string line;

    while (std::getline(file, line)) {
        if (isSkippableLine(line)) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() != 4) {
            continue;
        }

        CourseClass courseClass;
        courseClass.classId = std::stoi(parts[0]);
        courseClass.courseId = std::stoi(parts[1]);
        courseClass.professorId = std::stoi(parts[2]);
        courseClass.isActive = std::stoi(parts[3]) == 1;

        classes.push_back(courseClass);
    }

    return classes;
}

std::vector<Enrollment> loadEnrollments() {
    std::vector<Enrollment> enrollments;
    std::ifstream file(ENROLLMENTS_FILE);
    std::string line;

    while (std::getline(file, line)) {
        if (isSkippableLine(line)) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() != 4) {
            continue;
        }

        Enrollment enrollment;
        enrollment.enrollmentId = std::stoi(parts[0]);
        enrollment.classId = std::stoi(parts[1]);
        enrollment.studentId = std::stoi(parts[2]);
        enrollment.isActive = std::stoi(parts[3]) == 1;

        enrollments.push_back(enrollment);
    }

    return enrollments;
}

std::vector<Grade> loadGrades() {
    std::vector<Grade> grades;
    std::ifstream file(GRADES_FILE);
    std::string line;

    while (std::getline(file, line)) {
        if (isSkippableLine(line)) {
            continue;
        }

        std::vector<std::string> parts = splitLine(line, '|');

        if (parts.size() != 4) {
            continue;
        }

        Grade grade;
        grade.gradeId = std::stoi(parts[0]);
        grade.classId = std::stoi(parts[1]);
        grade.studentId = std::stoi(parts[2]);
        grade.score = std::stod(parts[3]);

        grades.push_back(grade);
    }

    return grades;
}

void saveUsers(const std::vector<User>& users) {
    std::ofstream file(USERS_FILE);

    for (const User& user : users) {
        file << user.id << "|"
             << user.firstName << "|"
             << user.lastName << "|"
             << user.idNumber << "|"
             << user.password << "|"
             << static_cast<int>(user.role) << "|"
             << user.isActive << "\n";
    }
}

void saveCourses(const std::vector<Course>& courses) {
    std::ofstream file(COURSES_FILE);

    for (const Course& course : courses) {
        file << course.courseId << "|"
             << course.name << "|"
             << course.units << "|"
             << course.isActive << "\n";
    }
}

void saveClasses(const std::vector<CourseClass>& classes) {
    std::ofstream file(CLASSES_FILE);

    for (const CourseClass& courseClass : classes) {
        file << courseClass.classId << "|"
             << courseClass.courseId << "|"
             << courseClass.professorId << "|"
             << courseClass.isActive << "\n";
    }
}

void saveEnrollments(const std::vector<Enrollment>& enrollments) {
    std::ofstream file(ENROLLMENTS_FILE);

    for (const Enrollment& enrollment : enrollments) {
        file << enrollment.enrollmentId << "|"
             << enrollment.classId << "|"
             << enrollment.studentId << "|"
             << enrollment.isActive << "\n";
    }
}

void saveGrades(const std::vector<Grade>& grades) {
    std::ofstream file(GRADES_FILE);

    for (const Grade& grade : grades) {
        file << grade.gradeId << "|"
             << grade.classId << "|"
             << grade.studentId << "|"
             << grade.score << "\n";
    }
}

int generateNewUserId(const std::vector<User>& users) {
    int maxId = 0;

    for (const User& user : users) {
        if (user.id > maxId) {
            maxId = user.id;
        }
    }

    return maxId + 1;
}

int generateNewCourseId(const std::vector<Course>& courses) {
    int maxId = 0;

    for (const Course& course : courses) {
        if (course.courseId > maxId) {
            maxId = course.courseId;
        }
    }

    return maxId + 1;
}

int generateNewClassId(const std::vector<CourseClass>& classes) {
    int maxId = 0;

    for (const CourseClass& courseClass : classes) {
        if (courseClass.classId > maxId) {
            maxId = courseClass.classId;
        }
    }

    return maxId + 1;
}

int generateNewEnrollmentId(const std::vector<Enrollment>& enrollments) {
    int maxId = 0;

    for (const Enrollment& enrollment : enrollments) {
        if (enrollment.enrollmentId > maxId) {
            maxId = enrollment.enrollmentId;
        }
    }

    return maxId + 1;
}

int generateNewGradeId(const std::vector<Grade>& grades) {
    int maxId = 0;

    for (const Grade& grade : grades) {
        if (grade.gradeId > maxId) {
            maxId = grade.gradeId;
        }
    }

    return maxId + 1;
}

User* findUserById(std::vector<User>& users, int id) {
    for (User& user : users) {
        if (user.id == id && user.isActive) {
            return &user;
        }
    }

    return nullptr;
}

Course* findCourseById(std::vector<Course>& courses, int courseId) {
    for (Course& course : courses) {
        if (course.courseId == courseId && course.isActive) {
            return &course;
        }
    }

    return nullptr;
}

CourseClass* findClassById(std::vector<CourseClass>& classes, int classId) {
    for (CourseClass& courseClass : classes) {
        if (courseClass.classId == classId && courseClass.isActive) {
            return &courseClass;
        }
    }

    return nullptr;
}

Enrollment* findEnrollmentById(std::vector<Enrollment>& enrollments, int enrollmentId) {
    for (Enrollment& enrollment : enrollments) {
        if (enrollment.enrollmentId == enrollmentId && enrollment.isActive) {
            return &enrollment;
        }
    }

    return nullptr;
}

Grade* findGradeById(std::vector<Grade>& grades, int gradeId) {
    for (Grade& grade : grades) {
        if (grade.gradeId == gradeId) {
            return &grade;
        }
    }

    return nullptr;
}

User* findUserByIdNumber(std::vector<User>& users, const std::string& idNumber) {
    for (User& user : users) {
        if (user.idNumber == idNumber && user.isActive) {
            return &user;
        }
    }

    return nullptr;
}

Grade* findGradeByStudentAndClass(std::vector<Grade>& grades, int studentId, int classId) {
    for (Grade& grade : grades) {
        if (grade.studentId == studentId && grade.classId == classId) {
            return &grade;
        }
    }

    return nullptr;
}

void initializeDefaultFiles() {
    std::ifstream usersCheck(USERS_FILE);

    if (!usersCheck.good() || usersCheck.peek() == std::ifstream::traits_type::eof()) {
        std::vector<User> users;

        User admin;
        admin.id = 1;
        admin.firstName = "Default";
        admin.lastName = "Admin";
        admin.idNumber = "admin";
        admin.password = "admin123";
        admin.role = ADMIN;
        admin.isActive = true;

        users.push_back(admin);
        saveUsers(users);
    }

    std::ofstream coursesCheck(COURSES_FILE, std::ios::app);
    std::ofstream classesCheck(CLASSES_FILE, std::ios::app);
    std::ofstream enrollmentsCheck(ENROLLMENTS_FILE, std::ios::app);
    std::ofstream gradesCheck(GRADES_FILE, std::ios::app);
}