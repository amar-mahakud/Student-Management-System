# Student Management System

A simple console-based Student Management System built in C++. It allows users to add, view, update, and delete student records, with data stored persistently in a binary file.

## Features

- **Add Student**: Enter roll number, name, age, course, and marks to create a new record.
- **Display All Students**: View all stored student records.
- **Update Student**: Search by roll number and edit an existing record's details.
- **Delete Student**: Search by roll number and remove a record from storage.
- **Persistent Storage**: Records are saved in a binary file (`students.dat`) so data remains available between program runs.

## How It Works

- Each student record is stored as a `Student` object containing roll number, name, age, course, and marks.
- Records are written to and read from `students.dat` using binary file I/O.
- Updating a record overwrites it in place; deleting a record rewrites the file excluding the deleted entry.

## How to Compile and Run

```bash
g++ StudentManagementSystem.cpp -o student_system
./student_system
```

On Windows:
```bash
g++ StudentManagementSystem.cpp -o student_system.exe
student_system.exe
```

## Menu Options

```
1. Add Student
2. Display All Students
3. Update Student
4. Delete Student
5. Exit
```

## Notes

- A `students.dat` file will be automatically created in the same directory when the first record is added.
- This project is intended as a learning exercise to demonstrate file handling, structs/classes, and basic CRUD operations in C++.

Author Amar

Developed as part of the Thiranex Internship Program.  
