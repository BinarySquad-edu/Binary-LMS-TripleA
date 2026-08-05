#include <iostream>
#include <vector>
#include "include/AdminMenu.h"
#include "include/FileManager.h"

int main() {

    initializeDefaultFiles();

    std::vector<User> users = loadUsers();
    std::cout << "Users count: " << users.size() << std::endl;

    for (const User& user : users) {
        std::cout << "------------------------" << std::endl;
        std::cout << "ID: " << user.id << std::endl;
        std::cout << "First name: " << user.firstName << std::endl;
        std::cout << "Last name: " << user.lastName << std::endl;
        std::cout << "ID number: " << user.idNumber << std::endl;
        std::cout << "Role: " << static_cast<int>(user.role) << std::endl;
        std::cout << "Active: "
                  << (user.isActive ? "Yes" : "No")
                  << std::endl;
    }
std::vector<Enrollment> enrollments;
    std::vector<Grade> grades;
    std::vector<CourseClass> classes;
    std::vector<Course> courses;

    showAdminMenu(
        users,
        enrollments,
        grades,
        classes,
        courses
    );
    
    return 0;
}
