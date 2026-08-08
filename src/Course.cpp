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



    cout << "\n===== ADD COURSE =====\n";



    string input;



    // Course Name

    while(true)
    {
        cout << "\nCourse Name: ";

        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "Course name cannot be empty. Try again.\n";
            continue;
        }



        course.name = input;

        break;
    }






    // Units

    while(true)
    {
        cout << "Units: ";


        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nOperation cancelled.\n";
            system("pause");
            return;
        }



        if(input.empty())
        {
            cout << "Units cannot be empty. Try again.\n";
            continue;
        }



        try
        {
            int units = stoi(input);



            if(units <= 0)
            {
                cout << "Units must be greater than zero.\n";
                continue;
            }



            course.units = units;

            break;
        }
        catch(...)
        {
            cout << "Invalid units. Try again.\n";
        }
    }







    course.courseId = generateNewCourseId(courses);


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




    cout << "\n===== COURSES =====\n\n";



    bool found = false;



    for(const Course& course : courses)
    {
        if(!course.isActive)
            continue;



        found = true;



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






    if(!found)
    {
        cout << "No active courses available.\n";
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
        if(course.isActive)
        {
            cout << "ID: "
                 << course.courseId
                 << " | "
                 << course.name
                 << " | "
                 << course.units
                 << " units\n";
        }
    }







    cout << "\n===== INACTIVE COURSES =====\n\n";



    for(const Course& course : courses)
    {
        if(!course.isActive)
        {
            cout << "ID: "
                 << course.courseId
                 << " | "
                 << course.name
                 << " | "
                 << course.units
                 << " units\n";
        }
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







    // Activate inactive course

    if(!course.isActive)
    {

        string answer;



        while(true)
        {
            cout << "\nThis course is inactive.\n";

            cout << "Activate this course? (Y/N): ";


            getline(cin,answer);



            if(isBack(answer))
            {
                cout << "\nOperation cancelled.\n";

                system("pause");

                return;
            }



            if(answer.empty())
            {
                cout << "Input cannot be empty.\n";
                continue;
            }




            char choice = toupper(answer[0]);



            if(choice == 'Y')
            {
                course.isActive = true;


                saveCourses(courses);



                cout << "\nCourse activated successfully.\n";

                break;
            }



            else if(choice == 'N')
            {
                cout << "\nOperation cancelled.\n";

                system("pause");

                return;
            }



            else
            {
                cout << "Enter only Y or N.\n";
            }
        }
    }








    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    string input;







    cout << "\n===== EDIT COURSE =====\n";








    // Name

    cout << "\nCurrent Name: "
         << course.name;



    while(true)
    {
        cout << "\nNew Name (Enter = Keep): ";



        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";

            system("pause");

            return;
        }



        if(input.empty())
        {
            break;
        }



        course.name = input;

        break;
    }









    // Units

    cout << "\nCurrent Units: "
         << course.units;





    while(true)
    {
        cout << "\nNew Units (Enter = Keep): ";



        getline(cin,input);



        if(isBack(input))
        {
            cout << "\nEdit cancelled.\n";

            system("pause");

            return;
        }



        if(input.empty())
        {
            break;
        }






        try
        {
            int units = stoi(input);



            if(units <= 0)
            {
                cout << "Units must be greater than zero.\n";
                continue;
            }




            course.units = units;

            break;

        }
        catch(...)
        {
            cout << "Invalid units. Try again.\n";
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



    cout << "\n===== ACTIVE COURSES =====\n\n";



    bool hasCourse = false;



    for(const Course& course : courses)
    {
        if(course.isActive)
        {
            hasCourse = true;


            cout << "ID: "
                 << course.courseId
                 << " | "
                 << course.name
                 << " | "
                 << course.units
                 << " units\n";
        }
    }



    if(!hasCourse)
    {
        cout << "\nNo active courses available.\n";

        system("pause");

        return;
    }




    int id;



    cout << "\nEnter Course ID to delete: ";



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
        cout << "\nCourse is already inactive.\n";

        system("pause");

        return;
    }






    string confirm;



    cin.ignore(numeric_limits<streamsize>::max(), '\n');



    while(true)
    {
        cout << "\nAre you sure you want to delete "
             << course.name
             << "? (Y/N): ";



        getline(cin,confirm);



        if(isBack(confirm))
        {
            cout << "\nDelete cancelled.\n";

            system("pause");

            return;
        }



        if(confirm.empty())
        {
            cout << "Input cannot be empty. Try again.\n";

            continue;
        }




        char answer = toupper(confirm[0]);



        if(answer == 'Y')
        {
            course.isActive = false;


            saveCourses(courses);



            cout << "\nCourse deleted successfully.\n";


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

