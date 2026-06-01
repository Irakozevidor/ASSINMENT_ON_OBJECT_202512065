#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

struct Student {
    string rollNumber;
    string name;
    string age;
};
Student students[100];
int totalStudents = 0;
void loadFromFile() {
    ifstream file("students.txt");
    totalStudents = 0;
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        getline(ss, students[totalStudents].rollNumber, ',');
        getline(ss, students[totalStudents].name, ',');
        getline(ss, students[totalStudents].age, ',');
        totalStudents++;
    }
    file.close();
}
void saveToFile() {
    ofstream file("students.txt");
    for (int i = 0; i < totalStudents; i++) {
        file << students[i].rollNumber << ","
             << students[i].name << ","
             << students[i].age << "\n";
    }
    file.close();
}
void showAllStudents() {
    cout << "\n---- Student List ----\n";
    cout << "Roll\t\tName\t\tAge\n";
    cout << "--------------------------------------\n";
    for (int i = 0; i < totalStudents; i++) {
        cout << students[i].rollNumber << "\t"
             << students[i].name << "\t\t"
             << students[i].age << "\n";
    }
    cout << "Total: " << totalStudents << " student(s)\n";
}
int findStudent(string roll) {
    for (int i = 0; i < totalStudents; i++) {
        if (students[i].rollNumber == roll) {
            return i;
        }
    }
    return -1;
}
void searchStudent() {
    string roll;
    cout << "Enter roll number: ";
    cin >> roll;

    int pos = findStudent(roll);
    if (pos != -1) {
        cout << "Found!  Name: " << students[pos].name
             << "  Age: " << students[pos].age << "\n";
    } else {
        cout << "Student not found.\n";
    }
}
void addStudent() {
    Student s;
    cout << "Enter roll number: "; cin >> s.rollNumber;

    if (findStudent(s.rollNumber) != -1) {
        cout << "This roll number already exists!\n";
        return;
    }

    cout << "Enter name: "; cin >> s.name;
    cout << "Enter age:  "; cin >> s.age;

    students[totalStudents] = s;
    totalStudents++;

    saveToFile();
    cout << "Student added successfully!\n";
    showAllStudents();
}
void updateStudent() {
    string roll;
    cout << "Enter roll number to update: "; cin >> roll;

    int pos = findStudent(roll);
    if (pos == -1) { cout << "Student not found.\n"; return; }

    cout << "Current  ->  Name: " << students[pos].name
         << "  Age: " << students[pos].age << "\n";
    cout << "Enter new name: "; cin >> students[pos].name;
    cout << "Enter new age:  "; cin >> students[pos].age;

    saveToFile();
    cout << "Student updated successfully!\n";
    showAllStudents();
}
void deleteStudent() {
    string roll;
    cout << "Enter roll number to delete: "; cin >> roll;

    int pos = findStudent(roll);
    if (pos == -1) { cout << "Student not found.\n"; return; }

    cout << "Delete " << students[pos].name << "? (y/n): ";
    char confirm; cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        for (int i = pos; i < totalStudents - 1; i++) {
            students[i] = students[i + 1];
        }
        totalStudents--;
        saveToFile();
        cout << "Student deleted successfully!\n";
        showAllStudents();
    } else {
        cout << "Deletion cancelled.\n";
    }
}
int main() {
    ifstream check("students.txt");
    bool isEmpty = !check.good() || check.peek() == ifstream::traits_type::eof();
    check.close();

    if (isEmpty) {
        ofstream file("students.txt");
        file << "202312051,lithacynthia,18\n"
             << "202312052,dessama,18\n"
             << "202312053,david,20\n";
        file.close();
    }

    loadFromFile();

    int choice;
    do {
        cout << "\n===== Student Management System =====\n"
             << "1. Display All Students\n"
             << "2. Search Student\n"
             << "3. Update Student\n"
             << "4. Delete Student\n"
             << "5. Exit\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: showAllStudents(); break;
            case 2: searchStudent();   break;
            case 3: updateStudent();   break;
            case 4: deleteStudent();   break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 5);
    
    return 0;
}