#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

struct Student {
    int rollNo;
    string name;
    float marks[3];
    float average;
    char grade;
};

// --- Function to calculate grade ---
char calculateGrade(float avg) {
    if (avg >= 90) return 'A';
    else if (avg >= 75) return 'B';
    else if (avg >= 50) return 'C';
    else return 'F';
}

// --- Add a student ---
void addStudent(vector<Student> &students) {
    Student s;
    cout << "\nEnter Roll Number: ";
    cin >> s.rollNo;
    cout << "Enter Name: ";
    cin >> s.name;

    float sum = 0;
    for (int i = 0; i < 3; i++) {
        cout << "Enter marks for Subject " << i+1 << ": ";
        cin >> s.marks[i];
        sum += s.marks[i];
    }
    s.average = sum / 3;
    s.grade = calculateGrade(s.average);

    students.push_back(s);
    cout << "✅ Student added successfully!\n";
}

// --- Display all students ---
void displayStudents(const vector<Student> &students) {
    cout << "\n--- Student Records ---\n";
    for (auto &s : students) {
        cout << "Roll: " << s.rollNo
             << " | Name: " << s.name
             << " | Average: " << s.average
             << " | Grade: " << s.grade << endl;
    }
}

// --- Search student by roll number ---
void searchStudent(const vector<Student> &students) {
    int roll;
    cout << "Enter Roll Number to search: ";
    cin >> roll;
    for (auto &s : students) {
        if (s.rollNo == roll) {
            cout << "\nFound Student: " << s.name
                 << " | Average: " << s.average
                 << " | Grade: " << s.grade << endl;
            return;
        }
    }
    cout << "❌ Student not found!\n";
}

// --- Update student details ---
void updateStudent(vector<Student> &students) {
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;
    for (auto &s : students) {
        if (s.rollNo == roll) {
            cout << "Updating details for " << s.name << endl;
            cout << "Enter new name: ";
            cin >> s.name;
            float sum = 0;
            for (int i = 0; i < 3; i++) {
                cout << "Enter marks for Subject " << i+1 << ": ";
                cin >> s.marks[i];
                sum += s.marks[i];
            }
            s.average = sum / 3;
            s.grade = calculateGrade(s.average);
            cout << "✅ Student updated successfully!\n";
            return;
        }
    }
    cout << "❌ Student not found!\n";
}

// --- Delete student ---
void deleteStudent(vector<Student> &students) {
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;
    for (auto it = students.begin(); it != students.end(); it++) {
        if (it->rollNo == roll) {
            students.erase(it);
            cout << "✅ Student deleted successfully!\n";
            return;
        }
    }
    cout << "❌ Student not found!\n";
}

// --- Save to file ---
void saveToFile(const vector<Student> &students) {
    ofstream out("students.txt");
    for (auto &s : students) {
        out << s.rollNo << " " << s.name << " "
            << s.marks[0] << " " << s.marks[1] << " " << s.marks[2] << "\n";
    }
    out.close();
    cout << "💾 Records saved to students.txt\n";
}

// --- Load from file ---
void loadFromFile(vector<Student> &students) {
    ifstream in("students.txt");
    Student s;
    while (in >> s.rollNo >> s.name >> s.marks[0] >> s.marks[1] >> s.marks[2]) {
        float sum = s.marks[0] + s.marks[1] + s.marks[2];
        s.average = sum / 3;
        s.grade = calculateGrade(s.average);
        students.push_back(s);
    }
    in.close();
    cout << "📂 Records loaded from file!\n";
}

// --- Show topper ---
void showTopper(const vector<Student> &students) {
    if (students.empty()) {
        cout << "No students available!\n";
        return;
    }
    Student topper = students[0];
    for (auto &s : students) {
        if (s.average > topper.average) topper = s;
    }
    cout << "\n🏆 Topper: " << topper.name
         << " | Roll: " << topper.rollNo
         << " | Average: " << topper.average
         << " | Grade: " << topper.grade << endl;
}

// --- Main menu ---
int main() {
    vector<Student> students;
    loadFromFile(students);  // Load previous records

    int choice;
    do {
        cout << "\n===== Student Grade Management System =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Show Topper";
        cout << "\n7. Save & Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(students); break;
            case 2: displayStudents(students); break;
            case 3: searchStudent(students); break;
            case 4: updateStudent(students); break;
            case 5: deleteStudent(students); break;
            case 6: showTopper(students); break;
            case 7: saveToFile(students); cout << "Exiting...\n"; break;
            default: cout << "❌ Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
