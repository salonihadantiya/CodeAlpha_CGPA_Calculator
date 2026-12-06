#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Subject
{
    string name;
    float grade;
    float credits;
    float points;
};

void calculateCGPA()
{
    string studentName;
    int semesters;

    float overallCredits = 0;
    float overallPoints = 0;

    cout << "\nEnter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Number of Semesters: ";
    cin >> semesters;

    if (semesters <= 0)
    {
        cout << "Invalid number of semesters!\n";
        return;
    }

    ofstream file("result.txt", ios::app);

    if (!file)
    {
        cout << "Error opening result file!\n";
        return;
    }

    cout << fixed << setprecision(2);
    file << fixed << setprecision(2);

    cout << "\n===== STUDENT RESULT =====\n";
    cout << "Student Name: " << studentName << endl;

    file << "\n===== STUDENT RESULT =====\n";
    file << "Student Name: " << studentName << endl;

    for (int s = 1; s <= semesters; s++)
    {
        int n;
        float semesterCredits = 0;
        float semesterPoints = 0;

        cout << "\n===== SEMESTER " << s << " =====\n";
        cout << "Enter Number of Subjects: ";
        cin >> n;

        if (n <= 0)
        {
            cout << "Invalid number of subjects!\n";
            file.close();
            return;
        }

        vector<Subject> subjects(n);

        for (int i = 0; i < n; i++)
        {
            cout << "\nSubject " << i + 1 << endl;

            cout << "Enter Subject Name: ";
            cin >> subjects[i].name;

            cout << "Enter Grade (0-10): ";
            cin >> subjects[i].grade;

            cout << "Enter Credit Hours: ";
            cin >> subjects[i].credits;

            if (subjects[i].grade < 0 ||
                subjects[i].grade > 10 ||
                subjects[i].credits <= 0)
            {
                cout << "Invalid input!\n";
                file.close();
                return;
            }

            subjects[i].points =
                subjects[i].grade * subjects[i].credits;

            semesterPoints += subjects[i].points;
            semesterCredits += subjects[i].credits;
        }

        float semesterGPA = semesterPoints / semesterCredits;

        overallPoints += semesterPoints;
        overallCredits += semesterCredits;

        cout << "\nSemester " << s << " Details:\n";

        file << "\nSemester " << s << " Details:\n";

        for (int i = 0; i < n; i++)
        {
            cout << subjects[i].name
                 << " | Grade: " << subjects[i].grade
                 << " | Credits: " << subjects[i].credits
                 << " | Points: " << subjects[i].points << endl;

            file << subjects[i].name
                 << " | Grade: " << subjects[i].grade
                 << " | Credits: " << subjects[i].credits
                 << " | Points: " << subjects[i].points << endl;
        }

        cout << "Total Semester Credits: " << semesterCredits << endl;
        cout << "Total Semester Points: " << semesterPoints << endl;
        cout << "Semester GPA: " << semesterGPA << endl;

        file << "Total Semester Credits: " << semesterCredits << endl;
        file << "Total Semester Points: " << semesterPoints << endl;
        file << "Semester GPA: " << semesterGPA << endl;
    }

    float cgpa = overallPoints / overallCredits;

    cout << "\n===== OVERALL RESULT =====\n";
    cout << "Total Credits: " << overallCredits << endl;
    cout << "Total Grade Points: " << overallPoints << endl;
    cout << "Overall CGPA: " << cgpa << endl;

    file << "\n===== OVERALL RESULT =====\n";
    file << "Total Credits: " << overallCredits << endl;
    file << "Total Grade Points: " << overallPoints << endl;
    file << "Overall CGPA: " << cgpa << endl;

    file.close();

    cout << "\nResult saved successfully!\n";
}

void viewResult()
{
    ifstream file("result.txt");

    if (!file)
    {
        cout << "\nNo saved result found!\n";
        return;
    }

    string line;

    cout << "\n===== SAVED RESULTS =====\n";

    while (getline(file, line))
    {
        cout << line << endl;
    }

    file.close();
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== CGPA CALCULATOR =====\n";
        cout << "1. Calculate GPA and CGPA\n";
        cout << "2. View Saved Result\n";
        cout << "3. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                calculateCGPA();
                break;

            case 2:
                viewResult();
                break;

            case 3:
                cout << "Thank you for using CGPA Calculator!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 3);

    return 0;
}
