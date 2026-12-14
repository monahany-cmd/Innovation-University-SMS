// ===========================================================================
//  INNOVATION UNIVERSITY - STUDENT MANAGEMENT SYSTEM (C++17)
//  Console UI & menu controller.
//
//  Core logic is built on custom, pointer-based data structures (no STL
//  containers for the primary logic): a Doubly Linked List (primary storage),
//  a Binary Search Tree (O(log n) ID index), a LIFO Undo Stack, and a
//  Max-Heap for Dean's Honor List extraction.
//
//  Build:  g++ -std=c++17 -O2 src/main.cpp -o InnovationSMS
//  Run:    ./InnovationSMS   (optionally pass a CSV path as the first arg)
// ===========================================================================

#include "Student.h"
#include "DoublyLinkedList.h"
#include "StudentBST.h"
#include "UndoStack.h"
#include "MaxHeap.h"

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <limits>

using namespace std;

// ===========================================================================
//  Presentation helpers
// ===========================================================================

static void printHeaderRow() {
    cout << left
         << setw(12) << "ID"
         << setw(28) << "Full Name"
         << setw(11) << "Dept"
         << setw(6)  << "Year"
         << right << setw(7) << "GPA" << "   "
         << left << setw(8) << "Credits" << "\n";
    cout << string(72, '-') << "\n";
}

static void printStudent(const Student& s) {
    cout << left
         << setw(12) << s.id
         << setw(28) << s.fullName
         << setw(11) << s.department
         << setw(6)  << s.academicYear
         << right << fixed << setprecision(2) << setw(7) << s.gpa << "   "
         << left << setw(8) << s.completedCredits << "\n";
}

// Free-function visitors (passed to the data structures as callbacks).
static void visitPrint(const Student& s) { printStudent(s); }

static int g_matchCount = 0;
static void visitPrintCounting(const Student& s) {
    printStudent(s);
    ++g_matchCount;
}

// ===========================================================================
//  StudentManager — owns the structures and keeps them in sync
// ===========================================================================
class StudentManager {
    StudentDoublyLinkedList list; // authoritative storage
    StudentBST index;             // secondary ID index (holds copies)
    UndoStack history;            // reversible DELETE / UPDATE actions

public:
    int size() const { return list.size(); }

    // --- loading -----------------------------------------------------------

    // Insert without logging to the undo history (used during seeding).
    void addInternal(const Student& s) {
        list.insert(s);
        index.insert(s);
    }

    int loadFromCsv(const string& path) {
        ifstream in(path);
        if (!in.is_open()) return -1;

        string line;
        bool firstLine = true;
        int loaded = 0;
        while (getline(in, line)) {
            if (line.empty()) continue;
            // Skip the header row if present.
            if (firstLine) {
                firstLine = false;
                if (line.find("id") != string::npos &&
                    line.find("fullName") != string::npos)
                    continue;
            }
            stringstream ss(line);
            string idStr, name, dept, yearStr, gpaStr, creditsStr;
            if (!getline(ss, idStr, ',')) continue;
            getline(ss, name, ',');
            getline(ss, dept, ',');
            getline(ss, yearStr, ',');
            getline(ss, gpaStr, ',');
            getline(ss, creditsStr, ',');

            try {
                Student s(stoi(idStr), name, dept,
                          stoi(yearStr), stod(gpaStr), stoi(creditsStr));
                addInternal(s);
                ++loaded;
            } catch (...) {
                // Ignore malformed rows.
            }
        }
        return loaded;
    }

    // --- operations --------------------------------------------------------

    // [1] Add a new student (logged so it is not undoable by design — undo
    //     targets destructive DELETE / UPDATE actions per the spec).
    bool addStudent(const Student& s) {
        if (index.search(s.id) != nullptr) return false; // duplicate ID
        list.insert(s);
        index.insert(s);
        return true;
    }

    // [2] O(log n) BST search by ID.
    const Student* searchById(int id) const { return index.search(id); }

    // [3] O(n) partial text search over name / department.
    int searchByText(const string& query) {
        g_matchCount = 0;
        list.searchByText(query, visitPrintCounting);
        return g_matchCount;
    }

    // [4] Update — snapshots the prior record onto the undo stack.
    bool updateStudent(int id, const Student& updated) {
        StudentDoublyLinkedList::Node* node = list.findById(id);
        if (!node) return false;

        UndoAction action{ ActionType::UPDATE_STUDENT, node->data };
        history.push(action);

        node->data = updated;    // refresh authoritative storage
        index.remove(id);        // refresh the ID index (ID is unchanged)
        index.insert(updated);
        return true;
    }

    // [5] Delete — snapshots the removed record for rollback.
    bool deleteStudent(int id) {
        Student removed;
        if (!list.removeById(id, removed)) return false;
        index.remove(id);
        history.push(UndoAction{ ActionType::DELETE_STUDENT, removed });
        return true;
    }

    // [6] Undo the most recent destructive action.
    bool undo(string& describeOut) {
        UndoAction action;
        if (!history.pop(action)) return false;

        if (action.type == ActionType::DELETE_STUDENT) {
            list.insert(action.snapshot);
            index.insert(action.snapshot);
            describeOut = "Restored deleted student " +
                          to_string(action.snapshot.id) +
                          " (" + action.snapshot.fullName + ")";
        } else { // UPDATE_STUDENT
            StudentDoublyLinkedList::Node* node =
                list.findById(action.snapshot.id);
            if (node) node->data = action.snapshot;
            index.remove(action.snapshot.id);
            index.insert(action.snapshot);
            describeOut = "Reverted update on student " +
                          to_string(action.snapshot.id) +
                          " (" + action.snapshot.fullName + ")";
        }
        return true;
    }

    // [7] BST in-order traversal (ascending by ID).
    void displayAllById() const {
        if (list.empty()) { cout << "  (no students)\n"; return; }
        printHeaderRow();
        index.inOrder(visitPrint);
    }

    // [8] Sorting on the linked list.
    void displaySorted(const string& key, bool ascending, int mode) {
        if (mode == 1)      list.mergeSortBy(key, ascending);
        else if (mode == 2) list.selectionSortBy(key, ascending);
        else                list.bubbleSortBy(key, ascending);

        if (list.empty()) { cout << "  (no students)\n"; return; }
        printHeaderRow();
        list.front(); // no-op guard
        for (auto* cur = list.front(); cur; cur = cur->next)
            printStudent(cur->data);
    }

    // [9] Dean's Honor List via max-heap extraction.
    void displayTopK(int k) {
        int n = list.size();
        if (n == 0) { cout << "  (no students)\n"; return; }
        Student* arr = new Student[n];
        int count = list.toArray(arr);

        TopPerformersHeap heap(arr, count);
        if (k > count) k = count;

        printHeaderRow();
        for (int i = 0; i < k && !heap.empty(); ++i) {
            Student top = heap.extractMax();
            cout << setw(2) << (i + 1) << ". ";
            printStudent(top);
        }
        delete[] arr;
    }

    // [10] Department analytics.
    void departmentAnalytics() {
        int n = list.size();
        if (n == 0) { cout << "  (no students)\n"; return; }

        Student* arr = new Student[n];
        int count = list.toArray(arr);

        // Fixed, known department set keeps this STL-container-free.
        const char* depts[] = { "CS", "AI", "IS", "SE", "CyberSec" };
        const int NUM = 5;
        double sum[NUM]    = {0};
        int    total[NUM]  = {0};
        int    pass[NUM]   = {0};
        int    fail[NUM]   = {0};

        const double PASS_THRESHOLD = 2.0;

        for (int i = 0; i < count; ++i) {
            for (int d = 0; d < NUM; ++d) {
                if (arr[i].department == depts[d]) {
                    sum[d]   += arr[i].gpa;
                    total[d] += 1;
                    if (arr[i].gpa >= PASS_THRESHOLD) pass[d]++; else fail[d]++;
                    break;
                }
            }
        }
        delete[] arr;

        cout << left << setw(12) << "Department"
             << right << setw(10) << "Students"
             << setw(12) << "Avg GPA"
             << setw(8)  << "Pass"
             << setw(8)  << "Fail" << "\n";
        cout << string(50, '-') << "\n";
        for (int d = 0; d < NUM; ++d) {
            double avg = total[d] ? sum[d] / total[d] : 0.0;
            cout << left << setw(12) << depts[d]
                 << right << setw(10) << total[d]
                 << fixed << setprecision(2) << setw(12) << avg
                 << setw(8) << pass[d]
                 << setw(8) << fail[d] << "\n";
        }
    }
};

// ===========================================================================
//  Input helpers
// ===========================================================================

static void flushLine() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { flushLine(); return value; }
        cout << "  ! Please enter a valid number.\n";
        flushLine();
    }
}

static double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) { flushLine(); return value; }
        cout << "  ! Please enter a valid number.\n";
        flushLine();
    }
}

static string readLineStr(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// ===========================================================================
//  Menu
// ===========================================================================

static void printMenu() {
    cout << "\n"
         << "====================================================================\n"
         << "      INNOVATION UNIVERSITY - STUDENT MANAGEMENT SYSTEM (C++)\n"
         << "====================================================================\n"
         << " [1] Add New Student Record          (Doubly Linked List + BST)\n"
         << " [2] Search Student by ID            (O(log n) BST Search)\n"
         << " [3] Search Student by Name / Major  (Linear String Search)\n"
         << " [4] Update Student GPA / Details    (Pushes backup to Undo Stack)\n"
         << " [5] Delete Student Record           (O(1) Pointer Unlink + Backup)\n"
         << " [6] Undo Last Delete / Update       (LIFO Stack Pop)\n"
         << " [7] Display All Students (By ID)    (BST In-Order Traversal)\n"
         << " [8] Sort Students by GPA            (Merge Sort vs Selection Sort)\n"
         << " [9] Show Dean's Honor List (Top 10) (Max-Heap Extraction)\n"
         << " [10] Department Analytics & Stats   (Average GPA & Pass/Fail Count)\n"
         << " [0] Exit & Free Heap Memory         (Destructor Cleanup)\n"
         << "====================================================================\n";
}

int main(int argc, char** argv) {
    StudentManager mgr;

    // Resolve the seed dataset from common run locations.
    const string candidates[] = {
        (argc > 1 ? string(argv[1]) : string()),
        "data/students_100.csv",
        "../data/students_100.csv",
        "students_100.csv"
    };
    int loaded = -1;
    for (const string& path : candidates) {
        if (path.empty()) continue;
        loaded = mgr.loadFromCsv(path);
        if (loaded >= 0) {
            cout << "Loaded " << loaded << " student records from \""
                 << path << "\".\n";
            break;
        }
    }
    if (loaded < 0) {
        cout << "WARNING: could not locate students_100.csv. "
                "Starting with an empty database.\n"
                "         (Pass a CSV path as the first argument, or run from "
                "the project root.)\n";
    }

    while (true) {
        printMenu();
        int choice = readInt("\nSelect an option: ");

        switch (choice) {
            case 1: {
                cout << "\n--- Add New Student ---\n";
                int id = readInt("University ID (8 digits): ");
                if (mgr.searchById(id)) {
                    cout << "  ! A student with ID " << id << " already exists.\n";
                    break;
                }
                string name = readLineStr("Full Name: ");
                string dept = readLineStr("Department (CS/AI/IS/SE/CyberSec): ");
                int year    = readInt("Academic Year (1-4): ");
                double gpa  = readDouble("GPA (0.00-4.00): ");
                int credits = readInt("Completed Credits: ");
                if (mgr.addStudent(Student(id, name, dept, year, gpa, credits)))
                    cout << "  + Student added. Total records: "
                         << mgr.size() << "\n";
                else
                    cout << "  ! Could not add student (duplicate ID).\n";
                break;
            }
            case 2: {
                cout << "\n--- Search by University ID (BST) ---\n";
                int id = readInt("Enter University ID: ");
                const Student* found = mgr.searchById(id);
                if (found) { printHeaderRow(); printStudent(*found); }
                else cout << "  ! No student found with ID " << id << ".\n";
                break;
            }
            case 3: {
                cout << "\n--- Search by Name / Department (Linear) ---\n";
                string q = readLineStr("Enter name or department fragment: ");
                cout << "\n";
                int matches = mgr.searchByText(q);
                cout << "\n  " << matches << " match(es) found.\n";
                break;
            }
            case 4: {
                cout << "\n--- Update Student ---\n";
                int id = readInt("University ID to update: ");
                const Student* existing = mgr.searchById(id);
                if (!existing) {
                    cout << "  ! No student found with ID " << id << ".\n";
                    break;
                }
                cout << "Current record:\n";
                printHeaderRow(); printStudent(*existing);

                Student updated = *existing;
                cout << "\nEnter new values (blank name keeps current):\n";
                string name = readLineStr("Full Name: ");
                if (!name.empty()) updated.fullName = name;
                string dept = readLineStr("Department: ");
                if (!dept.empty()) updated.department = dept;
                updated.academicYear   = readInt("Academic Year (1-4): ");
                updated.gpa            = readDouble("GPA (0.00-4.00): ");
                updated.completedCredits = readInt("Completed Credits: ");

                if (mgr.updateStudent(id, updated))
                    cout << "  ~ Record updated. Previous state saved to Undo Stack.\n";
                else
                    cout << "  ! Update failed.\n";
                break;
            }
            case 5: {
                cout << "\n--- Delete Student ---\n";
                int id = readInt("University ID to delete: ");
                if (mgr.deleteStudent(id))
                    cout << "  - Student " << id
                         << " deleted. Backup saved to Undo Stack.\n";
                else
                    cout << "  ! No student found with ID " << id << ".\n";
                break;
            }
            case 6: {
                cout << "\n--- Undo Last Action ---\n";
                string msg;
                if (mgr.undo(msg)) cout << "  ^ " << msg << "\n";
                else cout << "  ! Nothing to undo.\n";
                break;
            }
            case 7: {
                cout << "\n--- All Students (ascending by ID) ---\n";
                mgr.displayAllById();
                break;
            }
            case 8: {
                cout << "\n--- Sort Students ---\n";
                cout << " Sort key:  [1] GPA   [2] Name\n";
                int keyChoice = readInt(" Choose key: ");
                string key = (keyChoice == 2) ? "name" : "gpa";

                cout << " Order:     [1] Ascending   [2] Descending\n";
                int ord = readInt(" Choose order: ");
                bool ascending = (ord != 2);

                cout << " Algorithm: [1] Merge Sort O(n log n)   "
                        "[2] Selection Sort O(n^2)   [3] Bubble Sort O(n^2)\n";
                int mode = readInt(" Choose algorithm: ");

                cout << "\n";
                mgr.displaySorted(key, ascending, mode);
                break;
            }
            case 9: {
                cout << "\n--- Dean's Honor List (Top 10 by GPA) ---\n";
                mgr.displayTopK(10);
                break;
            }
            case 10: {
                cout << "\n--- Department Analytics ---\n";
                mgr.departmentAnalytics();
                break;
            }
            case 0: {
                cout << "\nFreeing heap memory and exiting. Goodbye!\n";
                return 0; // destructors release all nodes
            }
            default:
                cout << "  ! Invalid option. Please choose 0-10.\n";
        }
    }
}
