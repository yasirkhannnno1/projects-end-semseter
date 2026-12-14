#include <iostream>
#include <string>
#include <fstream>
using namespace std;
struct Student
{
    string id;
    string name;
    string password;
    int present;
    int totalClasses;
    int m1;
    int m2;
    int m3;
};
Student students[100];
int totalStudents = 0;
int saveToFile()
{
    ofstream file("students.txt");
    file << totalStudents << endl;
    for (int i = 0; i < totalStudents; i++)
    {
        file << students[i].id << " ";
        file << students[i].name << " ";
        file << students[i].password << " ";
        file << students[i].present << " ";
        file << students[i].totalClasses << " ";
        file << students[i].m1 << " ";
        file << students[i].m2 << " ";
        file << students[i].m3 << endl;
    }
    file.close();
    return 0;
}
int loadFromFile()
{
    ifstream file("students.txt");
    if (!file)
    {
        return 0;
    }
    file >> totalStudents;
    for (int i = 0; i < totalStudents; i++)
    {
        file >> students[i].id;
        file >> students[i].name;
        file >> students[i].password;
        file >> students[i].present;
        file >> students[i].totalClasses;
        file >> students[i].m1;
        file >> students[i].m2;
        file >> students[i].m3;
    }
    file.close();
    return 0;
}
int findStudent(string searchID)
{
    for (int i = 0; i < totalStudents; i++)
    {
        if (students[i].id == searchID)
        {
            return i;
        }
    }
    return -1;
}
int main()
{
    loadFromFile();
    int choice, adminChoice, studentChoice, attChoice, marksChoice;
    //    Login Details
    string adminUser = "hashim";
    string adminPass = "hashim123";
    string studentID = "80910";
    string studentPass = "student123";
    string inputUser, inputPass;
    while (true)
    {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Admin Login\n";
        cout << "2. Student Login\n";
        cout << "3. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            // ===== ADMIN LOGIN =====
            cout << "\n===== ADMIN LOGIN =====\n";
            cout << "Enter Admin Username: ";
            cin >> inputUser;
            cout << "Enter Admin Password: ";
            cin >> inputPass;

            if (inputUser != adminUser || inputPass != adminPass)
            {
                cout << "Wrong Username or Password! Access Denied\n";
                continue;
            }
            cout << "Admin Login Successful! Welcome " << inputUser << endl;

            // ===== ADMIN SUB-MENU =====
            while (true)
            {
                cout << "\n===== ADMIN MENU =====\n";
                cout << "1. Add Student\n";
                cout << "2. View All Students\n";
                cout << "3. Search Student\n";
                cout << "4. Attendance Management\n";
                cout << "5. Marks Management\n";
                cout << "6. Logout\n";
                cout << "Enter Choice: ";
                cin >> adminChoice;

                if (adminChoice == 1)
                {
                    cout << "Enter Student ID: ";
                    cin >> students[totalStudents].id;
                    cout << "Enter Student Name: ";
                    cin >> students[totalStudents].name;
                    cout << "Enter Student Password: ";
                    cin >> students[totalStudents].password;
                    students[totalStudents].present = 0;
                    students[totalStudents].totalClasses = 0;
                    students[totalStudents].m1 = 0;
                    students[totalStudents].m2 = 0;
                    students[totalStudents].m3 = 0;
                    totalStudents++;
                    saveToFile();
                    cout << "Student Added Successfully!\n";
                }
                else if (adminChoice == 2)
                {
                    if (totalStudents == 0)
                    {
                        cout << "No Students Found!\n";
                    }
                    else
                    {
                        for (int i = 0; i < totalStudents; i++)
                        {
                            cout << "ID: ";
                            cout << students[i].id;
                            cout << " | Name: ";
                            cout << students[i].name << endl;
                        }
                    }
                }
                else if (adminChoice == 3)
                {
                    string searchID;
                    cout << "Enter ID to Search: ";
                    cin >> searchID;
                    int index;
                    index = findStudent(searchID);
                    if (index == -1)
                    {
                        cout << "Student Not Found!\n";
                    }
                    else
                    {
                        cout << "Found: ";
                        cout << students[index].name << endl;
                    }
                }
                else if (adminChoice == 4)
                {
                    cout << "\n===== ATTENDANCE MENU =====\n";
                    cout << "1. Mark Attendance\n";
                    cout << "2. View Attendance\n";
                    cout << "3. Back\n";
                    cout << "Enter Choice: ";
                    cin >> attChoice;
                    if (attChoice == 1)
                    {
                        string searchID;
                        cout << "Enter Student ID: ";
                        cin >> searchID;
                        int index;
                        index = findStudent(searchID);
                        if (index == -1)
                        {
                            cout << "Student Not Found!\n";
                        }
                        else
                        {
                            students[index].totalClasses++;
                            char ch;
                            cout << "Present? (y/n): ";
                            cin >> ch;
                            if (ch == 'y' || ch == 'Y')
                            {
                                students[index].present++;
                            }
                            saveToFile();
                            cout << "Mark Attendance Done!\n";
                        }
                    }
                    else if (attChoice == 2)
                    {
                        for (int i = 0; i < totalStudents; i++)
                        {
                            cout << students[i].name;
                            cout << " : ";
                            cout << students[i].present;
                            cout << "/";
                            cout << students[i].totalClasses << endl;
                        }
                    }
                    else
                    {
                        cout << "Back to Admin Menu\n";
                    }
                }
                else if (adminChoice == 5)
                {
                    cout << "\n===== MARKS MENU =====\n";
                    cout << "1. Enter Marks\n";
                    cout << "2. View Result\n";
                    cout << "3. Back\n";
                    cout << "Enter Choice: ";
                    cin >> marksChoice;
                    if (marksChoice == 1)
                    {
                        string searchID;
                        cout << "Enter Student ID: ";
                        cin >> searchID;
                        int index;
                        index = findStudent(searchID);
                        if (index == -1)
                        {
                            cout << "Student Not Found!\n";
                        }
                        else
                        {
                            cout << "Enter Marks 1: ";
                            cin >> students[index].m1;
                            cout << "Enter Marks 2: ";
                            cin >> students[index].m2;
                            cout << "Enter Marks 3: ";
                            cin >> students[index].m3;
                            saveToFile();
                            cout << "Enter Marks Done!\n";
                        }
                    }
                    else if (marksChoice == 2)
                    {
                        for (int i = 0; i < totalStudents; i++)
                        {
                            int total;
                            total = students[i].m1 + students[i].m2 + students[i].m3;
                            cout << students[i].name;
                            cout << " Total: ";
                            cout << total;
                            cout << " Average: ";
                            cout << total / 3.0 << endl;
                        }
                    }
                    else
                    {
                        cout << "Back to Admin Menu\n";
                    }
                }
                else if (adminChoice == 6)
                {
                    cout << "Logout Successful\n";
                    break;
                }
                else {
                    cout << "Invalid Choice\n";
                }
            }
        }
        else if (choice == 2)
        {
            // ===== STUDENT LOGIN =====
            cout << "\n===== STUDENT LOGIN =====\n";
            cout << "Enter Student ID: ";
            cin >> inputUser;
            cout << "Enter Student Password: ";
            cin >> inputPass;

            int loginIndex;
            loginIndex = findStudent(inputUser);
            bool oldLogin;
            bool newLogin;
            oldLogin = (inputUser == studentID && inputPass == studentPass);
            newLogin = (loginIndex != -1 && students[loginIndex].password == inputPass);

            if (oldLogin == false && newLogin == false) {
                cout << "Wrong ID or Password! Access Denied\n";
                continue;
            }
            cout << "Student Login Successful! Welcome Student ID: " << inputUser << endl;

            // ===== STUDENT SUB-MENU =====
            while (true)
            {
                cout << "\n===== STUDENT MENU =====\n";
                cout << "1. View My Profile\n";
                cout << "2. View My Attendance\n";
                cout << "3. View My Marks\n";
                cout << "4. Logout\n";
                cout << "Enter Choice: ";
                cin >> studentChoice;

                if (studentChoice == 1)
                {
                    if (loginIndex != -1)
                    {
                        cout << "ID: ";
                        cout << students[loginIndex].id << endl;
                        cout << "Name: ";
                        cout << students[loginIndex].name << endl;
                    }
                    else
                    {
                        cout << "ID: ";
                        cout << inputUser << endl;
                    }
                }
                else if (studentChoice == 2)
                {
                    if (loginIndex != -1)
                    {
                        cout << "Attendance: ";
                        cout << students[loginIndex].present;
                        cout << "/";
                        cout << students[loginIndex].totalClasses << endl;
                    }
                    else
                    {
                        cout << "No Attendance Record!\n";
                    }
                }
                else if (studentChoice == 3)
                {
                    if (loginIndex != -1)
                    {
                        int total;
                        total = students[loginIndex].m1 + students[loginIndex].m2 + students[loginIndex].m3;
                        cout << "Marks: ";
                        cout << students[loginIndex].m1;
                        cout << ", ";
                        cout << students[loginIndex].m2;
                        cout << ", ";
                        cout << students[loginIndex].m3 << endl;
                        cout << "Total: ";
                        cout << total << endl;
                        cout << "Average: ";
                        cout << total / 3.0 << endl;
                    }
                    else
                    {
                        cout << "No Marks Found!\n";
                    }
                }
                else if (studentChoice == 4) {
                    cout << "Logout Successful\n";
                    break;
                }
                else cout << "Invalid Choice\n";
            }
        }
        else if (choice == 3)
        {
            cout << "Program Exit\n";
            break;
        }
        else
        {
            cout << "Invalid Choice\n";
        }
    }
    return 0;
}
