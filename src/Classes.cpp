#include "../include/Classes.h"
#include "../include/Course.h"
#include "../include/User.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

#include <iostream>
#include <vector>
#include <limits>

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
        cout << "No active courses available.\n";

        system("pause");

        return;
    }







    int courseId;



    cout << "\nEnter Course ID: ";

    courseId = getValidChoice(1,100000);






    int courseIndex = findCourseIndexById(courses,courseId);





    if(courseIndex == -1 || !courses[courseIndex].isActive)
    {
        cout << "Invalid course ID.\n";

        system("pause");

        return;
    }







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
        cout << "No professors available.\n";

        system("pause");

        return;
    }







    int professorId;



    cout << "\nEnter Professor ID: ";

    professorId = getValidChoice(1,100000);







    if(!isProfessor(professorId,users))
    {
        cout << "Invalid professor ID.\n";

        system("pause");

        return;
    }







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




    cout << "\n===== CLASSES =====\n\n";




    for(const CourseClass& courseClass : classes)
    {
        if(!courseClass.isActive)
            continue;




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
                professorName = user.firstName + " " + user.lastName;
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





    system("pause");
}

void editClass()
{
    system("cls");


    vector<CourseClass> classes = loadClasses();
    vector<Course> courses = loadCourses();
    vector<User> users = loadUsers();




    cout << "\n===== ACTIVE CLASSES =====\n\n";



    for(const CourseClass& courseClass : classes)
    {
        if(courseClass.isActive)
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
                    professorName = user.firstName + " " + user.lastName;
                    break;
                }
            }



            cout << "Class ID: "
                 << courseClass.classId
                 << " | Course: "
                 << courseName
                 << " | Professor: "
                 << professorName
                 << endl;
        }
    }






    cout << "\n===== INACTIVE CLASSES =====\n\n";



    for(const CourseClass& courseClass : classes)
    {
        if(!courseClass.isActive)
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
                    professorName = user.firstName + " " + user.lastName;
                    break;
                }
            }



            cout << "Class ID: "
                 << courseClass.classId
                 << " | Course: "
                 << courseName
                 << " | Professor: "
                 << professorName
                 << endl;
        }
    }







    int id;



    cout << "\nEnter Class ID to edit: ";

    id = getValidChoice(1,100000);







    int index = -1;



    for(int i = 0; i < classes.size(); i++)
    {
        if(classes[i].classId == id)
        {
            index = i;
            break;
        }
    }







    if(index == -1)
    {
        cout << "\nClass not found.\n";

        system("pause");

        return;
    }







    CourseClass& courseClass = classes[index];








    if(!courseClass.isActive)
    {
        char answer;



        cout << "\nThis class is inactive.\n";
        cout << "Do you want to activate this class? (Y/N): ";

        cin >> answer;



        answer = toupper(answer);




        if(answer == 'Y')
        {
            courseClass.isActive = true;


            saveClasses(classes);



            cout << "\nClass activated successfully.\n";



            char continueEdit;



            cout << "Continue editing this class? (Y/N): ";

            cin >> continueEdit;



            continueEdit = toupper(continueEdit);




            if(continueEdit != 'Y')
            {
                system("pause");
                return;
            }
        }
        else
        {
            cout << "\nOperation cancelled.\n";

            system("pause");
            return;
        }
    }







    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    string input;






    cout << "\nCurrent Course: ";



    for(const Course& course : courses)
    {
        if(course.courseId == courseClass.courseId)
        {
            cout << course.name;
            break;
        }
    }




    cout << "\nNew Course ID (Enter = Keep): ";

    getline(cin,input);






    if(!input.empty())
    {
        try
        {
            int newCourseId = stoi(input);


            int courseIndex = findCourseIndexById(courses,newCourseId);



            if(courseIndex != -1 && courses[courseIndex].isActive)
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







    cout << "\nCurrent Professor: ";



    for(const User& user : users)
    {
        if(user.id == courseClass.professorId)
        {
            cout << user.firstName
                 << " "
                 << user.lastName;

            break;
        }
    }






    cout << "\nNew Professor ID (Enter = Keep): ";

    getline(cin,input);






    if(!input.empty())
    {
        try
        {
            int newProfessorId = stoi(input);



            if(isProfessor(newProfessorId,users))
            {
                courseClass.professorId = newProfessorId;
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
        if(courseClass.isActive)
        {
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
                    professorName = user.firstName + " " + user.lastName;
                    break;
                }
            }




            cout << "Class ID: "
                 << courseClass.classId
                 << " | Course: "
                 << courseName
                 << " | Professor: "
                 << professorName
                 << endl;
        }
    }






    if(!hasClass)
    {
        cout << "No active classes available.\n";

        system("pause");

        return;
    }







    int id;



    cout << "\nEnter Class ID: ";

    id = getValidChoice(1,100000);






    int index = findClassIndexById(classes,id);







    if(index == -1)
    {
        cout << "\nClass not found.\n";

        system("pause");

        return;
    }







    if(!classes[index].isActive)
    {
        cout << "\nClass is already deleted.\n";

        system("pause");

        return;
    }







    CourseClass& courseClass = classes[index];






    char confirm;



    cout << "\nAre you sure you want to delete this class? (Y/N): ";

    cin >> confirm;



    confirm = toupper(confirm);






    if(confirm != 'Y')
    {
        cout << "\nDelete cancelled.\n";

        system("pause");

        return;
    }







    courseClass.isActive = false;







    saveClasses(classes);







    cout << "\nClass deleted successfully.\n";



    system("pause");
}
