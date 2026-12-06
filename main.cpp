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
    int n;

    float totalCredits = 0;
    float totalPoints = 0;

    cout << "\nEnter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Number of Subjects: ";
    cin >> n;

    if(n <= 0)
    {
        cout << "Invalid number of subjects!\n";
        return;
    }

    vector<Subject> subjects(n);

    for(int i = 0; i < n; i++)
    {
        cout << "\nSubject " << i + 1 << endl;

        cout << "Enter Subject Name: ";
        cin >> subjects[i].name;

        cout << "Enter Grade (0-10): ";
        cin >> subjects[i].grade;

        cout << "Enter Credit Hours: ";
        cin >> subjects[i].credits;

        if(subjects[i].grade < 0 ||
           subjects[i].grade > 10 ||
           subjects[i].credits <= 0)
        {
            cout << "Invalid input!\n";
            return;
        }

        subjects[i].points =
            subjects[i].grade * subjects[i].credits;

        totalPoints += subjects[i].points;
        totalCredits += subjects[i].credits;
    }

    float cgpa = totalPoints / totalCredits;

    cout << fixed << setprecision(2);

    cout << "\n===== STUDENT RESULT =====\n";
    cout << "Student Name: " << studentName << endl;

    for(int i = 0; i < n; i++)
    {
        cout << subjects[i].name
             << " | Grade: " << subjects[i].grade
             << " | Credits: " << subjects[i].credits
             << " | Points: " << subjects[i].points << endl;
    }

    cout << "Total Credits: " << totalCredits << endl;
    cout << "Total Grade Points: " << totalPoints << endl;
    cout << "Final CGPA: " << cgpa << endl;

    ofstream file("result.txt", ios::app);

    if(!file)
    {
        cout << "Error saving result!\n";
        return;
    }

    file << fixed << setprecision(2);
    file << "\n===== STUDENT RESULT =====\n";
    file << "Student Name: " << studentName << endl;

    for(int i = 0; i < n; i++)
    {
        file << subjects[i].name
             << " | Grade: " << subjects[i].grade
             << " | Credits: " << subjects[i].credits
             << " | Points: " << subjects[i].points << endl;
    }

    file << "Total Credits: " << totalCredits << endl;
    file << "Total Grade Points: " << totalPoints << endl;
    file << "Final CGPA: " << cgpa << endl;

    file.close();

    cout << "\nResult saved successfully!\n";
}

void viewResult()
{
    ifstream file("result.txt");

    if(!file)
    {
        cout << "\nNo saved result found!\n";
        return;
    }

    string line;

    cout << "\n===== SAVED RESULTS =====\n";

    while(getline(file, line))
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
        cout << "1. Calculate CGPA\n";
        cout << "2. View Saved Result\n";
        cout << "3. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch(choice)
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

    } while(choice != 3);

    return 0;
}
