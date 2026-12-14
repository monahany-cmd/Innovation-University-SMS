#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>

using namespace std;

// ---------------------------------------------------------------------------
// Core record used across every data structure in the system.
// ---------------------------------------------------------------------------
struct Student {
    int id;                 // Unique 8-digit Innovation University ID (e.g., 25030001)
    string fullName;        // Student's Full Name
    string department;      // CS, AI, IS, SE, or CyberSec
    int academicYear;       // Year 1 to 4
    double gpa;             // Cumulative GPA (0.00 - 4.00)
    int completedCredits;   // Total credit hours earned

    Student()
        : id(0), fullName(""), department(""),
          academicYear(0), gpa(0.0), completedCredits(0) {}

    Student(int id_, const string& name_, const string& dept_,
            int year_, double gpa_, int credits_)
        : id(id_), fullName(name_), department(dept_),
          academicYear(year_), gpa(gpa_), completedCredits(credits_) {}
};

#endif // STUDENT_H
