#include "../include/Classes.h"
#include "../include/Course.h"
#include "../include/User.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>

using namespace std;


void showClassManagementMenu();
void addClass();
void editClass();
void deleteClass();
void viewClasses();


void showClassManagementMenu()
{
    int choice;


    while(true)
    {
        clearScreen();


        cout << "\n===== MANAGE CLASSES =====\n";
        cout << "1. Add Class\n";
        cout << "2. Edit Class\n";
        cout << "3. Delete Class\n";
        cout << "4. View Classes\n";
        cout << "5. Back\n";


        cout << "Choice: ";

        choice = getValidChoice(1,5);



        switch(choice)
        {
            case 1:
                addClass();
                break;


            case 2:
                editClass();
                break;


            case 3:
                deleteClass();
                break;


            case 4:
                viewClasses();
                break;


            case 5:
                return;
        }
    }
}


void addClass()
{
    system("cls");

    vector<CourseClass> classes = loadClasses();
    vector<Course> courses = loadCourses();
    vector<User> users = loadUsers();

    cout << "\n===== ADD CLASS =====\n";


    // =========================
    // AVAILABLE COURSES
    // =========================

    cout << "\nAvailable Courses:\n\n";

    bool hasCourse = false;

    for(const Course& course : courses)
    {
        if(course.isActive)
        {
            hasCourse = true;

            cout << course.courseId
                 << ". "
                 << course.name
                 << " ("
                 << course.units
                 << " units)"
                 << endl;
        }
    }


    if(!hasCourse)
    {
        cout << "\nNo active courses available.\n";
        system("pause");
        return;
    }


    // =========================
    // COURSE ID
    // =========================

    string input;

    int courseId;

    while(true)
    {
        cout << "\nEnter Course ID (or type back): ";

        getline(cin, input);


        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }


        if(input.empty())
        {
            cout << "Course ID cannot be empty. Try again.\n";
            continue;
        }


        try
        {
            size_t position;

            courseId = stoi(input, &position);


            if(position != input.length())
            {
                cout << "Invalid Course ID. Enter a number.\n";
                continue;
            }


            if(courseId < 1 || courseId > 100000)
            {
                cout << "Invalid Course ID. Try again.\n";
                continue;
            }


            break;
        }
        catch(...)
        {
            cout << "Invalid Course ID. Enter a number.\n";
        }
    }


    int courseIndex = findCourseIndexById(courses, courseId);


    if(courseIndex == -1 || !courses[courseIndex].isActive)
    {
        cout << "\nInvalid course ID.\n";
        system("pause");
        return;
    }


    // =========================
    // AVAILABLE PROFESSORS
    // =========================

    cout << "\nAvailable Professors:\n\n";

    bool hasProfessor = false;

    for(const User& user : users)
    {
        if(user.role == PROFESSOR && user.isActive)
        {
            hasProfessor = true;

            cout << user.id
                 << ". "
                 << user.firstName
                 << " "
                 << user.lastName
                 << endl;
        }
    }


    if(!hasProfessor)
    {
        cout << "\nNo professors available.\n";
        system("pause");
        return;
    }


    // =========================
    // PROFESSOR ID
    // =========================

    int professorId;

    while(true)
    {
        cout << "\nEnter Professor ID (or type back): ";

        getline(cin, input);


        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }


        if(input.empty())
        {
            cout << "Professor ID cannot be empty. Try again.\n";
            continue;
        }


        try
        {
            size_t position;

            professorId = stoi(input, &position);


            if(position != input.length())
            {
                cout << "Invalid Professor ID. Enter a number.\n";
                continue;
            }


            if(professorId < 1 || professorId > 100000)
            {
                cout << "Invalid Professor ID. Try again.\n";
                continue;
            }


            break;
        }
        catch(...)
        {
            cout << "Invalid Professor ID. Enter a number.\n";
        }
    }


    if(!isProfessor(professorId, users))
    {
        cout << "\nInvalid professor ID.\n";
        system("pause");
        return;
    }


    // =========================
    // DUPLICATE CLASS CHECK
    // =========================

    for(const CourseClass& courseClass : classes)
    {
        if(courseClass.courseId == courseId &&
           courseClass.professorId == professorId)
        {
            if(courseClass.isActive)
            {
                cout << "\nThis class already exists with this professor.\n";
            }
            else
            {
                cout << "\nThis class already exists but is inactive.\n";
                cout << "Please activate it from Edit Class.\n";
            }

            system("pause");
            return;
        }
    }


    // =========================
    // CREATE CLASS
    // =========================

    CourseClass newClass;


    newClass.classId = generateNewClassId(classes);

    newClass.courseId = courseId;

    newClass.professorId = professorId;

    newClass.isActive = true;


    classes.push_back(newClass);


    saveClasses(classes);


    cout << "\nClass added successfully.\n";

    system("pause");
}


void viewClasses()
{
    system("cls");


    vector<CourseClass> classes = loadClasses();
    vector<Course> courses = loadCourses();
    vector<User> users = loadUsers();


    cout << "\n===== ACTIVE CLASSES =====\n\n";


    bool hasClass = false;


    for(const CourseClass& courseClass : classes)
    {
        if(!courseClass.isActive)
            continue;


        hasClass = true;


        string courseName = "Unknown";
        string professorName = "Unknown";


        // Find Course Name

        for(const Course& course : courses)
        {
            if(course.courseId == courseClass.courseId)
            {
                courseName = course.name;
                break;
            }
        }


        // Find Professor Name

        for(const User& user : users)
        {
            if(user.id == courseClass.professorId)
            {
                professorName =
                    user.firstName + " " + user.lastName;

                break;
            }
        }


        cout << "Class ID: "
             << courseClass.classId
             << endl;


        cout << "Course: "
             << courseName
             << endl;


        cout << "Professor: "
             << professorName
             << endl;


        cout << "---------------------\n";
    }


    if(!hasClass)
    {
        cout << "No active classes available.\n";
    }


    system("pause");
}


void editClass()
{
    system("cls");


    vector<CourseClass> classes = loadClasses();
    vector<Course> courses = loadCourses();
    vector<User> users = loadUsers();



    cout << "\n===== CLASSES =====\n\n";


    bool hasClass = false;



    for(const CourseClass& courseClass : classes)
    {
        string courseName = "Unknown";
        string professorName = "Unknown";



        for(const Course& course : courses)
        {
            if(course.courseId == courseClass.courseId)
            {
                courseName = course.name;
                break;
            }
        }



        for(const User& user : users)
        {
            if(user.id == courseClass.professorId)
            {
                professorName =
                    user.firstName + " " + user.lastName;

                break;
            }
        }



        cout << "Class ID: "
             << courseClass.classId
             << " | "
             << courseName
             << " | "
             << professorName;



        if(courseClass.isActive)
            cout << " (Active)";
        else
            cout << " (Inactive)";


        cout << endl;
    }



    if(classes.empty())
    {
        cout << "No classes available.\n";
        system("pause");
        return;
    }




    string input;

    int classId;



    while(true)
    {
        cout << "\nEnter Class ID to edit (or type back): ";


        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "Class ID cannot be empty.\n";
            continue;
        }



        try
        {
            classId = stoi(input);
            break;
        }
        catch(...)
        {
            cout << "Invalid ID. Try again.\n";
        }
    }





    int index = findClassIndexById(classes,classId);




    if(index == -1)
    {
        cout << "\nClass not found.\n";

        system("pause");

        return;
    }





    CourseClass& courseClass = classes[index];






    // ==========================
    // ACTIVATE INACTIVE CLASS
    // ==========================


    if(!courseClass.isActive)
    {
        char answer;



        while(true)
        {
            cout << "\nThis class is inactive.\n";
            cout << "Activate this class? (Y/N): ";


            cin >> answer;

            answer = toupper(answer);


            if(answer == 'Y' || answer == 'N')
                break;


            cout << "Enter only Y or N.\n";
        }



        cin.ignore(numeric_limits<streamsize>::max(),'\n');



        if(answer == 'N')
        {
            cout << "\nOperation cancelled.\n";

            system("pause");

            return;
        }



        courseClass.isActive = true;


        saveClasses(classes);


        cout << "\nClass activated successfully.\n";
    }






    // ==========================
    // EDIT COURSE
    // ==========================


    string currentCourse = "Unknown";



    for(const Course& course : courses)
    {
        if(course.courseId == courseClass.courseId)
        {
            currentCourse = course.name;
            break;
        }
    }



    cout << "\nCurrent Course: "
         << currentCourse;



    cout << "\nNew Course ID (Enter = Keep): ";



    getline(cin,input);




    if(isBack(input))
    {
        cout << "\nEdit cancelled.\n";

        system("pause");

        return;
    }




    if(!input.empty())
    {
        try
        {
            int newCourseId = stoi(input);


            int courseIndex =
                findCourseIndexById(courses,newCourseId);



            if(courseIndex != -1 &&
               courses[courseIndex].isActive)
            {
                courseClass.courseId = newCourseId;
            }
            else
            {
                cout << "Invalid course. Old value kept.\n";
            }

        }
        catch(...)
        {
            cout << "Invalid input. Old value kept.\n";
        }
    }






    // ==========================
    // EDIT PROFESSOR
    // ==========================


    string currentProfessor = "Unknown";



    for(const User& user : users)
    {
        if(user.id == courseClass.professorId)
        {
            currentProfessor =
                user.firstName + " " + user.lastName;

            break;
        }
    }




    cout << "\nCurrent Professor: "
         << currentProfessor;



    cout << "\nNew Professor ID (Enter = Keep): ";



    getline(cin,input);




    if(isBack(input))
    {
        cout << "\nEdit cancelled.\n";

        system("pause");

        return;
    }





    if(!input.empty())
    {
        try
        {
            int newProfessorId = stoi(input);



            if(isProfessor(newProfessorId,users))
            {
                courseClass.professorId =
                    newProfessorId;
            }
            else
            {
                cout << "Invalid professor. Old value kept.\n";
            }

        }
        catch(...)
        {
            cout << "Invalid input. Old value kept.\n";
        }
    }






    // ==========================
    // DUPLICATE CHECK
    // ==========================


    for(const CourseClass& item : classes)
    {
        if(item.classId != courseClass.classId &&
           item.courseId == courseClass.courseId &&
           item.professorId == courseClass.professorId)
        {
            cout << "\nA class with this course and professor already exists.\n";


            system("pause");

            return;
        }
    }





    saveClasses(classes);




    cout << "\nClass updated successfully.\n";


    system("pause");
}


void deleteClass()
{
    system("cls");


    vector<CourseClass> classes = loadClasses();
    vector<Course> courses = loadCourses();
    vector<User> users = loadUsers();



    cout << "\n===== DELETE CLASS =====\n\n";



    bool hasClass = false;



    for(const CourseClass& courseClass : classes)
    {
        if(!courseClass.isActive)
            continue;



        hasClass = true;



        string courseName = "Unknown";
        string professorName = "Unknown";



        for(const Course& course : courses)
        {
            if(course.courseId == courseClass.courseId)
            {
                courseName = course.name;
                break;
            }
        }




        for(const User& user : users)
        {
            if(user.id == courseClass.professorId)
            {
                professorName =
                    user.firstName + " " + user.lastName;

                break;
            }
        }




        cout << "Class ID: "
             << courseClass.classId
             << endl;


        cout << "Course: "
             << courseName
             << endl;


        cout << "Professor: "
             << professorName
             << endl;


        cout << "---------------------\n";
    }





    if(!hasClass)
    {
        cout << "No active classes available.\n";

        system("pause");

        return;
    }






    string input;

    int classId;




    while(true)
    {
        cout << "\nEnter Class ID to delete (or type back): ";


        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nDelete cancelled.\n";

            system("pause");

            return;
        }



        if(input.empty())
        {
            cout << "Class ID cannot be empty.\n";
            continue;
        }



        try
        {
            classId = stoi(input);
            break;
        }
        catch(...)
        {
            cout << "Invalid ID. Try again.\n";
        }
    }







    int index = findClassIndexById(classes,classId);






    if(index == -1)
    {
        cout << "\nClass not found.\n";

        system("pause");

        return;
    }







    CourseClass& courseClass = classes[index];







    if(!courseClass.isActive)
    {
        cout << "\nClass is already inactive.\n";

        system("pause");

        return;
    }






    string confirm;



    while(true)
    {
        cout << "\nAre you sure you want to delete this class? (Y/N): ";


        getline(cin,confirm);




        if(isBack(confirm))
        {
            cout << "\nDelete cancelled.\n";

            system("pause");

            return;
        }





        if(confirm.empty())
        {
            cout << "Input cannot be empty.\n";
            continue;
        }






        char answer = toupper(confirm[0]);





        if(answer == 'Y')
        {
            courseClass.isActive = false;


            saveClasses(classes);



            cout << "\nClass deleted successfully.\n";


            break;
        }





        else if(answer == 'N')
        {
            cout << "\nDelete cancelled.\n";

            break;
        }





        else
        {
            cout << "Please enter Y or N.\n";
        }
    }




    system("pause");
}
