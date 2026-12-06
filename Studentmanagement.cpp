// Student Management System - console based, menu driven, file persistent
// Compile: g++ -std=c++17 -o sms student_management.cpp
// Run:     ./sms

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

const string DATA_FILE = "students.txt";
const char DELIM = '|';

struct Student {
    int roll = 0;
    string name;
    int age = 0;
    string course;
    double marks = 0.0;
};

// ---------- Input helpers ----------

string readLine(const string& prompt, bool allowEmpty = false) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        // trim
        size_t a = s.find_first_not_of(" \t");
        size_t b = s.find_last_not_of(" \t");
        s = (a == string::npos) ? "" : s.substr(a, b - a + 1);
        if (s.empty() && !allowEmpty) {
            cout << "  Input cannot be empty.\n";
            continue;
        }
        replace(s.begin(), s.end(), DELIM, '/');  // keep file format safe
        return s;
    }
}

int readInt(const string& prompt, int lo, int hi, bool allowEmpty = false, int emptyValue = 0) {
    while (true) {
        string s = readLine(prompt, allowEmpty);
        if (s.empty() && allowEmpty) return emptyValue;
        try {
            size_t pos;
            int v = stoi(s, &pos);
            if (pos == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "  Enter a whole number between " << lo << " and " << hi << ".\n";
    }
}

double readDouble(const string& prompt, double lo, double hi, bool allowEmpty = false, double emptyValue = 0) {
    while (true) {
        string s = readLine(prompt, allowEmpty);
        if (s.empty() && allowEmpty) return emptyValue;
        try {
            size_t pos;
            double v = stod(s, &pos);
            if (pos == s.size() && v >= lo && v <= hi) return v;
        } catch (...) {}
        cout << "  Enter a number between " << lo << " and " << hi << ".\n";
    }
}

// ---------- Manager ----------

class StudentManager {
    vector<Student> students;

    int indexOf(int roll) const {
        for (size_t i = 0; i < students.size(); ++i)
            if (students[i].roll == roll) return static_cast<int>(i);
        return -1;
    }

    void save() const {
        ofstream out(DATA_FILE, ios::trunc);
        if (!out) {
            cout << "  Warning: could not write to " << DATA_FILE << "\n";
            return;
        }
        for (const auto& s : students)
            out << s.roll << DELIM << s.name << DELIM << s.age << DELIM
                << s.course << DELIM << s.marks << '\n';
    }

    static void printHeader() {
        cout << left << setw(8) << "Roll" << setw(24) << "Name" << setw(6) << "Age"
             << setw(20) << "Course" << setw(8) << "Marks" << '\n'
             << string(66, '-') << '\n';
    }

    static void printRow(const Student& s) {
        cout << left << setw(8) << s.roll << setw(24) << s.name.substr(0, 22)
             << setw(6) << s.age << setw(20) << s.course.substr(0, 18)
             << fixed << setprecision(2) << s.marks << '\n';
    }

public:
    void load() {
        students.clear();
        ifstream in(DATA_FILE);
        if (!in) return;  // first run: no file yet
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string roll, name, age, course, marks;
            if (!getline(ss, roll, DELIM) || !getline(ss, name, DELIM) ||
                !getline(ss, age, DELIM) || !getline(ss, course, DELIM) ||
                !getline(ss, marks, DELIM))
                continue;  // skip corrupt line
            try {
                Student s;
                s.roll = stoi(roll);
                s.name = name;
                s.age = stoi(age);
                s.course = course;
                s.marks = stod(marks);
                students.push_back(s);
            } catch (...) {}
        }
    }

    void add() {
        cout << "\n--- Add Student ---\n";
        Student s;
        s.roll = readInt("Roll number: ", 1, 999999);
        if (indexOf(s.roll) != -1) {
            cout << "  A student with that roll number already exists.\n";
            return;
        }
        s.name = readLine("Name: ");
        s.age = readInt("Age (3-100): ", 3, 100);
        s.course = readLine("Course: ");
        s.marks = readDouble("Marks (0-100): ", 0, 100);
        students.push_back(s);
        save();
        cout << "  Student added successfully.\n";
    }

    void displayAll() const {
        cout << "\n--- All Students ---\n";
        if (students.empty()) {
            cout << "  No records found.\n";
            return;
        }
        vector<Student> sorted = students;
        sort(sorted.begin(), sorted.end(),
             [](const Student& a, const Student& b) { return a.roll < b.roll; });
        printHeader();
        for (const auto& s : sorted) printRow(s);
        cout << "\nTotal: " << sorted.size() << " student(s)\n";
    }

    void search() const {
        cout << "\n--- Search Student ---\n";
        int roll = readInt("Roll number: ", 1, 999999);
        int i = indexOf(roll);
        if (i == -1) {
            cout << "  Student not found.\n";
            return;
        }
        printHeader();
        printRow(students[i]);
    }

    void update() {
        cout << "\n--- Update Student ---\n";
        int roll = readInt("Roll number of student to update: ", 1, 999999);
        int i = indexOf(roll);
        if (i == -1) {
            cout << "  Student not found.\n";
            return;
        }
        Student& s = students[i];
        cout << "Current record:\n";
        printHeader();
        printRow(s);
        cout << "\nPress Enter to keep the current value.\n";

        string name = readLine("New name [" + s.name + "]: ", true);
        if (!name.empty()) s.name = name;
        s.age = readInt("New age [" + to_string(s.age) + "]: ", 3, 100, true, s.age);
        string course = readLine("New course [" + s.course + "]: ", true);
        if (!course.empty()) s.course = course;
        s.marks = readDouble("New marks [" + to_string(static_cast<int>(s.marks)) + "]: ",
                             0, 100, true, s.marks);
        save();
        cout << "  Record updated successfully.\n";
    }

    void remove() {
        cout << "\n--- Delete Student ---\n";
        int roll = readInt("Roll number of student to delete: ", 1, 999999);
        int i = indexOf(roll);
        if (i == -1) {
            cout << "  Student not found.\n";
            return;
        }
        printHeader();
        printRow(students[i]);
        string confirm = readLine("Delete this record? (y/n): ");
        if (confirm == "y" || confirm == "Y") {
            students.erase(students.begin() + i);
            save();
            cout << "  Record deleted.\n";
        } else {
            cout << "  Deletion cancelled.\n";
        }
    }
};

// ---------- Main ----------

int main() {
    StudentManager manager;
    manager.load();

    while (true) {
        cout << "\n==============================\n"
             << "   STUDENT MANAGEMENT SYSTEM\n"
             << "==============================\n"
             << "1. Add Student\n"
             << "2. Display All Students\n"
             << "3. Search Student\n"
             << "4. Update Student\n"
             << "5. Delete Student\n"
             << "6. Exit\n"
             << "------------------------------\n";
        int choice = readInt("Enter choice: ", 1, 6);

        switch (choice) {
            case 1: manager.add(); break;
            case 2: manager.displayAll(); break;
            case 3: manager.search(); break;
            case 4: manager.update(); break;
            case 5: manager.remove(); break;
            case 6:
                cout << "Goodbye!\n";
                return 0;
        }
    }
}