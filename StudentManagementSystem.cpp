#include <iostream>
#include <fstream>
#include <cstdio>
using namespace std;

// ---------------- Student Class ----------------
class Student {
public:
    int rollNo;
    char name[50];
    int age;
    char course[30];
    float marks;

    void getData() {
        cout << "Enter Roll No: ";
        cin >> rollNo;
        cin.ignore();
        cout << "Enter Name: ";
        cin.getline(name, 50);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Course: ";
        cin.getline(course, 30);
        cout << "Enter Marks: ";
        cin >> marks;
    }

    void showData() {
        cout << "Roll No: " << rollNo << "\n";
        cout << "Name: " << name << "\n";
        cout << "Age: " << age << "\n";
        cout << "Course: " << course << "\n";
        cout << "Marks: " << marks << "\n";
        cout << "------------------------\n";
    }

    int getRollNo() {
        return rollNo;
    }
};

// ---------------- Add Student ----------------
void addStudent() {
    Student s;
    s.getData();

    fstream file;
    file.open("students.dat", ios::binary | ios::out | ios::app);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    file.write((char*)&s, sizeof(Student));
    file.close();

    cout << "Student record added successfully!\n";
}

// ---------------- Display All Students ----------------
void displayAllStudents() {
    Student s;
    fstream file;
    file.open("students.dat", ios::binary | ios::in);

    if (!file) {
        cout << "Error opening file or no records found!\n";
        return;
    }

    cout << "\n----- All Student Records -----\n";
    bool found = false;

    while (file.read((char*)&s, sizeof(Student))) {
        s.showData();
        found = true;
    }

    if (!found) {
        cout << "No records found.\n";
    }

    file.close();
}

// ---------------- Update Student ----------------
void updateStudent() {
    int roll;
    cout << "Enter Roll No of student to update: ";
    cin >> roll;

    Student s;
    fstream file;
    file.open("students.dat", ios::binary | ios::in | ios::out);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    bool found = false;

    while (file.read((char*)&s, sizeof(Student))) {
        if (s.getRollNo() == roll) {
            cout << "Current details:\n";
            s.showData();

            cout << "Enter new details:\n";
            s.getData();

            // Move the file pointer back to the start of this record
            int pos = -1 * (int)sizeof(Student);
            file.seekp(pos, ios::cur);

            file.write((char*)&s, sizeof(Student));

            found = true;
            cout << "Record updated successfully!\n";
            break;
        }
    }

    if (!found) {
        cout << "Student with Roll No " << roll << " not found.\n";
    }

    file.close();
}

// ---------------- Delete Student ----------------
void deleteStudent() {
    int roll;
    cout << "Enter Roll No of student to delete: ";
    cin >> roll;

    Student s;
    fstream file;
    ofstream tempFile;

    file.open("students.dat", ios::binary | ios::in);
    tempFile.open("temp.dat", ios::binary | ios::out);

    if (!file || !tempFile) {
        cout << "Error opening file!\n";
        return;
    }

    bool found = false;

    while (file.read((char*)&s, sizeof(Student))) {
        if (s.getRollNo() == roll) {
            found = true;
            continue; // skip writing this record to temp file
        }
        tempFile.write((char*)&s, sizeof(Student));
    }

    file.close();
    tempFile.close();

    // Remove original file and rename temp file to original name
    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found) {
        cout << "Student record deleted successfully!\n";
    } else {
        cout << "Student with Roll No " << roll << " not found.\n";
    }
}

// ---------------- Main Menu ----------------
int main() {
    int choice;

    do {
        cout << "\n===== Student Management System =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                cout << "Exiting program. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
