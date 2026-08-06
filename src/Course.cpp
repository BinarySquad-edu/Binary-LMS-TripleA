#include "../include/Course.h"
#include "../include/FileManager.h"
#include "../include/InputHandler.h"

#include <iostream>
#include <limits>

using namespace std;


void showCourseManagementMenu();
void addCourse();
void editCourse();
void deleteCourse();
void viewCourses();


void showCourseManagementMenu()
{
    int choice;

    while(true)
    {
        system("cls");

        cout << "\n===== COURSE MANAGEMENT =====\n";
        cout << "1. Add Course\n";
        cout << "2. Edit Course\n";
        cout << "3. Delete Course\n";
        cout << "4. View Courses\n";
        cout << "5. Back\n";

        cout << "Choice: ";

        choice = getValidChoice(1,5);


        if(choice == 5)
            break;


        switch(choice)
        {
            case 1:
            addCourse();
            break;

            case 2:
                editCourse();
                break;

            case 3:
                deleteCourse();
                break;

            case 4:
                viewCourses();
            break;

            default:
                cout << "Not implemented yet.\n";
                system("pause");
        }
    }
}

void addCourse()
{
    system("cls");

    vector<Course> courses = loadCourses();

    Course course;

    course.courseId = generateNewCourseId(courses);


    cout << "\n===== ADD COURSE =====\n";


    cout << "Course Name: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, course.name);


    cout << "Units: ";

    while(!(cin >> course.units) || course.units <=0)
    {
        cin.clear();
        cin.ignore(1000,'\n');

        cout << "Invalid units. Enter again: ";
    }


    course.isActive = true;


    courses.push_back(course);


    saveCourses(courses);


    cout << "\nCourse added successfully.\n";

    system("pause");
}

void viewCourses()
{
    system("cls");


    vector<Course> courses = loadCourses();


    cout << "\n===== COURSES =====\n";


    for(const Course& course : courses)
    {
        if(!course.isActive)
            continue;


        cout << "ID: "
             << course.courseId
             << endl;


        cout << "Name: "
             << course.name
             << endl;


        cout << "Units: "
             << course.units
             << endl;


        cout << "----------------\n";
    }


    system("pause");
}

void editCourse()
{
    system("cls");


    vector<Course> courses = loadCourses();


    cout << "\n===== ACTIVE COURSES =====\n\n";


    for(const Course& course : courses)
    {
        if(!course.isActive)
            continue;


        cout << "ID: "
            << course.courseId
            << " | "
            << course.name
            << " | "
            << course.units
            << " units\n";
    }



    cout << "\n===== INACTIVE COURSES =====\n\n";


    for(const Course& course : courses)
    {
        if(course.isActive)
            continue;


        cout << "ID: "
            << course.courseId
            << " | "
            << course.name
            << " | "
            << course.units
            << " units\n";
    }




    int id;


    cout << "\nEnter Course ID to edit: ";

    id = getValidChoice(1,100000);




    int index = findCourseIndexById(courses,id);




    if(index == -1)
    {
        cout << "\nCourse not found.\n";
        system("pause");
        return;
    }





    Course& course = courses[index];




    if(!course.isActive)
    {
        char answer;


        do
        {
            cout << "\nThis course is inactive.\n";
            cout << "Do you want to activate this course? (Y/N): ";

            cin >> answer;

            answer = toupper(answer);


            if(answer != 'Y' && answer != 'N')
            {
                cout << "Please enter only Y or N.\n";
            }


        }while(answer != 'Y' && answer != 'N');




        if(answer == 'Y')
        {
            course.isActive = true;


            saveCourses(courses);


            cout << "\nCourse activated successfully.\n";



            char editAnswer;



            cout << "Do you want to continue editing this course? (Y/N): ";

            cin >> editAnswer;


            editAnswer = toupper(editAnswer);



            if(editAnswer != 'Y')
            {
                system("pause");
                return;
            }


            cin.ignore(numeric_limits<streamsize>::max(), '\n');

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




    cout << "\n===== EDIT COURSE =====\n";



    cout << "\nCurrent Name: "
         << course.name;


    cout << "\nNew Name (Enter = Keep): ";

    getline(cin,input);



    if(!input.empty())
    {
        course.name = input;
    }




    cout << "\nCurrent Units: "
         << course.units;


    cout << "\nNew Units (Enter = Keep): ";


    getline(cin,input);



    if(!input.empty())
    {
        try
        {
            int units = stoi(input);


            if(units > 0)
            {
                course.units = units;
            }
            else
            {
                cout << "Invalid units. Old value kept.\n";
            }

        }
        catch(...)
        {
            cout << "Invalid units. Old value kept.\n";
        }
    }





    saveCourses(courses);



    cout << "\nCourse updated successfully.\n";


    system("pause");
}

void deleteCourse()
{
    system("cls");


    vector<Course> courses = loadCourses();



    cout << "\n===== DELETE COURSE =====\n";


    for(const Course& course : courses)
    {
        if(course.isActive)
        {
            cout << course.courseId
                 << " - "
                 << course.name
                 << endl;
        }
    }



    int id;

    cout << "\nEnter Course ID: ";

    id = getValidChoice(1,100000);



    int index = findCourseIndexById(courses,id);



    if(index == -1)
    {
        cout << "Course not found.\n";
        system("pause");
        return;
    }


    if(!courses[index].isActive)
{
    cout << "Course already deleted.\n";
    system("pause");
    return;
}


    char confirm;

    cout << "Are you sure? (Y/N): ";
    cin >> confirm;


    if(confirm!='Y' && confirm!='y')
    {
        cout << "Cancelled.\n";
        system("pause");
        return;
    }



    courses[index].isActive = false;


    saveCourses(courses);


    cout << "Course deleted successfully.\n";


    system("pause");
}
