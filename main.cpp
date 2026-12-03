// Online Course Management System
// Data Structure - Level 2 - Project 3
// Uses TWO Singly Linked Lists: one for Courses, one for Enrollments.

#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

// ======================= NODES =======================

struct Course {
    int id;
    string name;
    string instructor;
    int creditHours;
    Course* next;          // pointer to the next course
};

struct Enrollment {
    int id;
    string studentName;
    string studentNumber;
    int courseId;
    string date;
    Enrollment* next;      // pointer to the next enrollment
};

// The two heads (start) of the lists
Course* coursesHead = NULL;
Enrollment* enrollHead = NULL;

// ======================= HELPERS =======================

// Read an integer safely (no crash if user types letters)
int readInt(string message) {
    int x;
    cout << message;
    while (!(cin >> x)) {
        if (cin.eof()) exit(0);      // input ended: stop instead of looping forever
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid number, try again: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

// Read a full line of text (names can have spaces)
string readText(string message) {
    string s;
    cout << message;
    getline(cin, s);
    return s;
}

// Find a course by ID. Returns NULL if not found.
Course* findCourse(int id) {
    Course* cur = coursesHead;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

// Find an enrollment by ID. Returns NULL if not found.
Enrollment* findEnrollment(int id) {
    Enrollment* cur = enrollHead;
    while (cur != NULL) {
        if (cur->id == id) return cur;
        cur = cur->next;
    }
    return NULL;
}

// Does this course have any enrollments?
bool courseHasEnrollments(int courseId) {
    Enrollment* cur = enrollHead;
    while (cur != NULL) {
        if (cur->courseId == courseId) return true;
        cur = cur->next;
    }
    return false;
}

void printCourse(Course* c) {
    cout << "ID: " << c->id
         << " | Name: " << c->name
         << " | Instructor: " << c->instructor
         << " | Credit Hours: " << c->creditHours << endl;
}

void printEnrollment(Enrollment* e) {
    cout << "Enrollment ID: " << e->id
         << " | Student: " << e->studentName
         << " | Student No: " << e->studentNumber
         << " | Course ID: " << e->courseId
         << " | Date: " << e->date << endl;
}

// ======================= COURSES =======================

// Add a course at the END of the list
void addCourse() {
    int id = readInt("Course ID: ");
    if (findCourse(id) != NULL) {
        cout << "A course with this ID already exists!\n";
        return;
    }

    Course* newNode = new Course;
    newNode->id = id;
    newNode->name = readText("Course Name: ");
    newNode->instructor = readText("Instructor Name: ");
    newNode->creditHours = readInt("Credit Hours: ");
    newNode->next = NULL;

    if (coursesHead == NULL) {
        coursesHead = newNode;           // list was empty
    } else {
        Course* cur = coursesHead;
        while (cur->next != NULL)        // go to the last node
            cur = cur->next;
        cur->next = newNode;             // attach the new node
    }
    cout << "Course added successfully.\n";
}

void displayCourses() {
    if (coursesHead == NULL) {
        cout << "No courses yet.\n";
        return;
    }
    Course* cur = coursesHead;
    while (cur != NULL) {
        printCourse(cur);
        cur = cur->next;
    }
}

void searchCourse() {
    int id = readInt("Enter Course ID to search: ");
    Course* c = findCourse(id);
    if (c == NULL) cout << "Course not found.\n";
    else printCourse(c);
}

void updateCourse() {
    int id = readInt("Enter Course ID to update: ");
    Course* c = findCourse(id);
    if (c == NULL) {
        cout << "Course not found.\n";
        return;
    }
    c->name = readText("New Course Name: ");
    c->instructor = readText("New Instructor Name: ");
    c->creditHours = readInt("New Credit Hours: ");
    cout << "Course updated.\n";
}

// Delete a course ONLY if nobody is enrolled in it
void deleteCourse() {
    int id = readInt("Enter Course ID to delete: ");
    Course* c = findCourse(id);
    if (c == NULL) {
        cout << "Course not found.\n";
        return;
    }
    if (courseHasEnrollments(id)) {
        cout << "Cannot delete: this course has enrollments.\n";
        return;
    }

    if (coursesHead == c) {                  // deleting the first node
        coursesHead = c->next;
    } else {
        Course* prev = coursesHead;
        while (prev->next != c)              // find the node BEFORE c
            prev = prev->next;
        prev->next = c->next;                // skip over c
    }
    delete c;
    cout << "Course deleted.\n";
}

// ======================= ENROLLMENTS =======================

void enrollStudent() {
    int courseId = readInt("Course ID to enroll in: ");
    if (findCourse(courseId) == NULL) {
        cout << "This course does not exist!\n";
        return;
    }

    int id = readInt("Enrollment ID: ");
    if (findEnrollment(id) != NULL) {
        cout << "An enrollment with this ID already exists!\n";
        return;
    }

    Enrollment* newNode = new Enrollment;
    newNode->id = id;
    newNode->courseId = courseId;
    newNode->studentName = readText("Student Name: ");
    newNode->studentNumber = readText("Student Number: ");
    newNode->date = readText("Enrollment Date (e.g. 2026-11-28): ");
    newNode->next = NULL;

    if (enrollHead == NULL) {
        enrollHead = newNode;
    } else {
        Enrollment* cur = enrollHead;
        while (cur->next != NULL)
            cur = cur->next;
        cur->next = newNode;
    }
    cout << "Student enrolled successfully.\n";
}

void displayEnrollments() {
    if (enrollHead == NULL) {
        cout << "No enrollments yet.\n";
        return;
    }
    Enrollment* cur = enrollHead;
    while (cur != NULL) {
        printEnrollment(cur);
        cur = cur->next;
    }
}

void searchEnrollment() {
    cout << "1. Search by Enrollment ID\n2. Search by Student Number\n";
    int choice = readInt("Choice: ");

    if (choice == 1) {
        int id = readInt("Enrollment ID: ");
        Enrollment* e = findEnrollment(id);
        if (e == NULL) cout << "Not found.\n";
        else printEnrollment(e);
    }
    else if (choice == 2) {
        string num = readText("Student Number: ");
        bool found = false;
        Enrollment* cur = enrollHead;
        while (cur != NULL) {
            if (cur->studentNumber == num) {
                printEnrollment(cur);
                found = true;
            }
            cur = cur->next;
        }
        if (!found) cout << "Not found.\n";
    }
    else {
        cout << "Invalid choice.\n";
    }
}

void updateEnrollment() {
    int id = readInt("Enter Enrollment ID to update: ");
    Enrollment* e = findEnrollment(id);
    if (e == NULL) {
        cout << "Enrollment not found.\n";
        return;
    }

    int newCourse = readInt("New Course ID: ");
    if (findCourse(newCourse) == NULL) {
        cout << "This course does not exist!\n";
        return;
    }
    e->courseId = newCourse;
    e->studentName = readText("New Student Name: ");
    e->studentNumber = readText("New Student Number: ");
    e->date = readText("New Enrollment Date: ");
    cout << "Enrollment updated.\n";
}

void deleteEnrollment() {
    int id = readInt("Enter Enrollment ID to delete: ");
    Enrollment* e = findEnrollment(id);
    if (e == NULL) {
        cout << "Enrollment not found.\n";
        return;
    }

    if (enrollHead == e) {
        enrollHead = e->next;
    } else {
        Enrollment* prev = enrollHead;
        while (prev->next != e)
            prev = prev->next;
        prev->next = e->next;
    }
    delete e;
    cout << "Enrollment deleted.\n";
}

// ======================= BONUS =======================

// Show all students enrolled in one course
void showStudentsInCourse() {
    int courseId = readInt("Enter Course ID: ");
    Course* c = findCourse(courseId);
    if (c == NULL) {
        cout << "Course not found.\n";
        return;
    }

    cout << "Students in " << c->name << ":\n";
    bool found = false;
    Enrollment* cur = enrollHead;
    while (cur != NULL) {
        if (cur->courseId == courseId) {
            cout << "- " << cur->studentName
                 << " (" << cur->studentNumber << ")\n";
            found = true;
        }
        cur = cur->next;
    }
    if (!found) cout << "No students enrolled.\n";
}

// Sort enrollments by student name (Bubble Sort on the linked list).
// We swap the DATA inside the nodes, not the nodes themselves (easier).
void sortEnrollmentsByName() {
    if (enrollHead == NULL || enrollHead->next == NULL) {
        cout << "Nothing to sort.\n";
        return;
    }

    bool swapped;
    do {
        swapped = false;
        Enrollment* cur = enrollHead;
        while (cur->next != NULL) {
            if (cur->studentName > cur->next->studentName) {
                // swap all the data fields between the two nodes
                swap(cur->id, cur->next->id);
                swap(cur->studentName, cur->next->studentName);
                swap(cur->studentNumber, cur->next->studentNumber);
                swap(cur->courseId, cur->next->courseId);
                swap(cur->date, cur->next->date);
                swapped = true;
            }
            cur = cur->next;
        }
    } while (swapped);

    cout << "Enrollments sorted by student name.\n";
}

// ======================= MENUS =======================

void coursesMenu() {
    int choice;
    do {
        cout << "\n--- Courses Menu ---\n"
             << "1. Add course\n2. Display all courses\n3. Search by ID\n"
             << "4. Update course\n5. Delete course\n0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: addCourse(); break;
            case 2: displayCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void enrollmentsMenu() {
    int choice;
    do {
        cout << "\n--- Enrollments Menu ---\n"
             << "1. Enroll student\n2. Display all enrollments\n"
             << "3. Search enrollment\n4. Update enrollment\n"
             << "5. Delete enrollment\n"
             << "6. (Bonus) Show students in a course\n"
             << "7. (Bonus) Sort enrollments by student name\n0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: enrollStudent(); break;
            case 2: displayEnrollments(); break;
            case 3: searchEnrollment(); break;
            case 4: updateEnrollment(); break;
            case 5: deleteEnrollment(); break;
            case 6: showStudentsInCourse(); break;
            case 7: sortEnrollmentsByName(); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

// Free all memory before the program ends
void clearAll() {
    while (coursesHead != NULL) {
        Course* temp = coursesHead;
        coursesHead = coursesHead->next;
        delete temp;
    }
    while (enrollHead != NULL) {
        Enrollment* temp = enrollHead;
        enrollHead = enrollHead->next;
        delete temp;
    }
}

int main() {
    int choice;
    do {
        cout << "\n===== Online Course Management System =====\n"
             << "1. Manage Courses\n2. Manage Enrollments\n0. Exit\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: coursesMenu(); break;
            case 2: enrollmentsMenu(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    clearAll();
    return 0;
}
