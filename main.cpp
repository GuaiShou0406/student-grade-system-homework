#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

// ===== Template Functions =====
template <class T>
T getMax(T a, T b) {
    return (a > b) ? a : b;
}

template <class T>
T getMin(T a, T b) {
    return (a < b) ? a : b;
}

// ===== Student Struct =====
struct Student {
    string id;
    string name;
    int score;
};

// ===== Global Data =====
vector<Student> students;

// ===== Helper: find index by id =====
int findById(const string& id) {
    for (int i = 0; i < (int)students.size(); i++)
        if (students[i].id == id) return i;
    return -1;
}

// ===== Functions =====
void printMenu() {
    cout << "========================================" << endl;
    cout << "     Student Grade Management System" << endl;
    cout << "========================================" << endl;
    cout << " 1. Add student" << endl;
    cout << " 2. List all students" << endl;
    cout << " 3. Sort by score" << endl;
    cout << " 4. Search by ID" << endl;
    cout << " 5. Show statistics" << endl;
    cout << " 0. Exit" << endl;
    cout << "========================================" << endl;
}

void addStudent() {
    Student s;
    cout << "--- Add Student ---" << endl;
    cout << "Enter ID: ";
    cin >> s.id;
    cout << "Enter name: ";
    cin >> s.name;
    cout << "Enter score (0~100): ";
    cin >> s.score;

    if (s.score < 0 || s.score > 100) {
        cout << "Error: Score must be between 0 and 100." << endl;
        return;
    }

    int idx = findById(s.id);
    if (idx != -1) {
        cout << "ID " << s.id << " already exists. Overwrite? (y/n): ";
        char c; cin >> c;
        if (c != 'y' && c != 'Y') { cout << "Cancelled." << endl; return; }
        students[idx] = s;
        cout << "Updated: " << s.name << " (ID: " << s.id << ", Score: " << s.score << ")" << endl;
    } else {
        students.push_back(s);
        cout << "Added: " << s.name << " (ID: " << s.id << ", Score: " << s.score << ")" << endl;
    }
}

void listAllStudents() {
    if (students.empty()) { cout << "No student records found." << endl; return; }
    cout << "ID          Name        Score" << endl;
    cout << "------------------------------" << endl;
    for (const auto& s : students)
        cout << s.id << "        " << s.name << "        " << s.score << endl;
    cout << "Total: " << students.size() << " student(s)." << endl;
}

void sortByScore() {
    if (students.empty()) { cout << "No student records found." << endl; return; }

    vector<Student> sorted = students;
    sort(sorted.begin(), sorted.end(), [](const Student& a, const Student& b) {
        return a.score > b.score;
    });

    cout << "--- Sorted by Score (High to Low) ---" << endl;
    cout << "Rank  ID          Name        Score" << endl;
    cout << "------------------------------------" << endl;
    for (int i = 0; i < (int)sorted.size(); i++)
        cout << (i + 1) << "     " << sorted[i].id << "        " << sorted[i].name << "        " << sorted[i].score << endl;
}

void searchById() {
    cout << "Enter ID to search: ";
    string id; cin >> id;

    int idx = findById(id);
    if (idx == -1) {
        cout << "Student with ID " << id << " not found." << endl;
    } else {
        const Student& s = students[idx];
        cout << "--- Search Result ---" << endl;
        cout << "ID:     " << s.id << endl;
        cout << "Name:   " << s.name << endl;
        cout << "Score:  " << s.score << endl;
        cout << "Status: " << (s.score >= 60 ? "Pass" : "Fail") << endl;
    }
}

void showStatistics() {
    if (students.empty()) { cout << "No student records found." << endl; return; }

    int maxScore = students[0].score;
    int minScore = students[0].score;
    int sum = 0, pass = 0, fail = 0;

    for (const auto& s : students) {
        maxScore = getMax(maxScore, s.score);
        minScore = getMin(minScore, s.score);
        sum += s.score;
        if (s.score >= 60) pass++;
        else               fail++;
    }

    cout << "--- Statistics ---" << endl;
    cout << "Total students: " << students.size() << endl;
    cout << "Average score:  " << (double)sum / students.size() << endl;
    cout << "Highest score:  " << maxScore << endl;
    cout << "Lowest score:   " << minScore << endl;
    cout << "Passed:         " << pass << " student(s)" << endl;
    cout << "Failed:         " << fail << " student(s)" << endl;
}

int main() {
    int choice;
    do {
        printMenu();
        cout << "Enter choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
            case 1: addStudent();      break;
            case 2: listAllStudents(); break;
            case 3: sortByScore();     break;
            case 4: searchById();      break;
            case 5: showStatistics();  break;
            case 0: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice. Please try again." << endl;
        }
        cout << endl;
    } while (choice != 0);

    return 0;
}