#include <iostream>
#include <array>

using namespace std;

int main()
{
    struct Student
    {
        int id = 0;
        string name;
        float totalGrades = 0.0;
    };

    struct Subject
    {
        string name;
        float avgGrades = 0.0;
    };

    int numOfStudents = 2, numOfSubjects = 4;

//    cout << "Please enter the number of students: ";
//    cin >> numOfStudents;
//    cout << "\nPlease enter the number of subjects: ";
//    cin >> numOfSubjects;

    array<Student, 2> students;
    array<Subject, 4> subjects;

    for(int i = 0; i < numOfStudents; i++)
    {
        cout << "Please enter student no " << i+1 <<" name: ";
        cin >> students.at(i).name;
        students.at(i).id = i + 1;
    }

    cout << "\n\n";

    for(int i = 0; i < numOfSubjects; i++)
    {
        cout << "Please enter subject no " << i+1 <<" name: ";
        cin >> subjects.at(i).name;
    }

    cout << "\n\n";

    // studentsGrades[students][subjects]
    array<array<float, 4>, 2> studentsGrades;

    for(int i = 0; i < numOfStudents; i++)
    {
        for(int j = 0; j < numOfSubjects; j++)
        {
            cout << "Enter grade for " << students.at(i).name << " in " << subjects.at(j).name <<": ";
            cin >> studentsGrades.at(i).at(j);
        }
        cout << "\n";
    }

    cout << "\n\n--------------------------------------"
         << "All grades entered successfully!\n"
         << "--------------------------------------" ;

    float sum;

    for(int i = 0; i < numOfStudents; i++)
    {
        sum = 0.0;
        for(int j = 0; j < numOfSubjects; j++)
        {
            sum = sum + studentsGrades.at(i).at(j);
        }
        students.at(i).totalGrades = sum;
    }

    for(int i = 0; i < numOfSubjects; i++)
    {
        sum = 0.0;
        for(int j = 0; j < numOfStudents; j++)
        {
            sum = sum + studentsGrades.at(j).at(i);
        }
        subjects.at(i).avgGrades = sum / numOfStudents;
    }

    cout << "\n\n";
    cout << "Sum of each student grades:\n---------------------------";
    for (int i = 0; i < students.size(); i++)
    {
        cout << "\n" << students.at(i).name << "’s total grades = " << students.at(i).totalGrades;
    }

    cout << "\n\n\n";
    cout << "Average of each Subject grades:\n-------------------------------";
    for (int i = 0; i < subjects.size(); i++)
    {
        cout << "\n" << subjects.at(i).name << " average grades = " << subjects.at(i).avgGrades;
    }
    cout << "\n\n";

    return 0;
}
