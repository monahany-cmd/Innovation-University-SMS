# 🎓 Innovation University — Student Management System

![University](https://img.shields.io/badge/Innovation%20University-Faculty%20of%20Computers%20%26%20IT-6A0DAD?style=for-the-badge)
![Language](https://img.shields.io/badge/Language-C%2B%2B17-8A2BE2?style=for-the-badge&logo=cplusplus&logoColor=white)
![Course](https://img.shields.io/badge/Course-Data%20Structures%20%26%20Algorithms-9B30FF?style=for-the-badge)
![Database](https://img.shields.io/badge/Seed%20Records-100%20Students-4B0082?style=for-the-badge)

## 👩‍💻 Team & Authors

> **Project:** Innovation University — Student Management System (C++)
> **Course:** Data Structures & Algorithms

| Student Name | University ID |
| :--- | :---: |
| Mona Hany Abdelhamid | `25030093` |
| Raghad Shaker Abdelmawla | `25030107` |
| Nada Fathy Ebrahim | `25030294` |

## 🚀 How to Run

**Option A — Run the pre-built executable (Windows):**

```bash
# From the project root (so it finds data/students_100.csv):
./InnovationSMS.exe
```

**Option B — Build from source (any OS with g++ / clang / MSVC):**

```bash
g++ -std=c++17 -O2 src/main.cpp -o InnovationSMS
./InnovationSMS                      # run from the project root
# or point it at the dataset explicitly:
./InnovationSMS data/students_100.csv
```

The program auto-loads `data/students_100.csv` on startup, then shows the
interactive menu. Choose option `0` to exit and free all heap memory.

## 📋 Table of Contents

1. [Project Overview](#-project-overview)
2. [Data Structures & Algorithmic Architecture](#-data-structures--algorithmic-architecture)
3. [Time & Space Complexity Analysis](#-time--space-complexity-analysis)
4. [System Features & Menu Operations](#-system-features--menu-operations)
5. [Student Record Schema](#-student-record-schema)
6. [Directory Structure & Compilation](#-directory-structure--compilation)
7. [Embedded Student Database (100 Records)](#-embedded-student-database-100-records)

## 🎯 Project Overview

Managing academic records manually or with static arrays introduces rigid memory limits, slow lookups, and high error rates during updates or ranking calculations. The **Innovation University Student Management System** solves this by implementing custom, pointer-based **Data Structures in C++** from scratch—without relying on pre-built STL containers (`list`, `map`, etc.) for core logic—demonstrating deep mastery of memory management, pointers, recursion, and algorithmic efficiency.

## 🧠 Data Structures & Algorithmic Architecture

To ensure every operation in the system runs efficiently and directly reflects core **Data Structures** course concepts, the architecture integrates four classic structures:

### 1. Doubly Linked List (`StudentDoublyLinkedList`) — *Primary Dynamic Storage*

* **Why it is used:** Unlike static arrays, a Doubly Linked List allocates heap memory dynamically (`new` / `delete`) as students enroll or withdraw, eliminating overflow limits and allowing $O(1)$ insertion/deletion once a node pointer is located.
* **Bidirectional Traversal:** Each `Node` maintains both `next` and `prev` pointers, enabling forward iteration (ascending rankings) and backward iteration (descending rankings) seamlessly.

### 2. Binary Search Tree (`StudentBST`) — *Fast ID Indexing*

* **Why it is used:** Searching a linked list sequentially takes $O(n)$ time. By maintaining a secondary **Binary Search Tree (BST)** keyed by `University_ID`, student lookups by ID drop to $O(\log n)$ average time.
* **In-Order Traversal:** Automatically outputs all students sorted in ascending order by their University ID without modifying the underlying linked list.

### 3. Stack (`UndoStack`) — *Action History & Rollback*

* **Why it is used:** Follows the **LIFO (Last-In, First-Out)** principle to track recent `DELETE` and `UPDATE` operations. If an administrator accidentally deletes or modifies a student record, popping the top state from the stack restores the previous record immediately.

### 4. Priority Queue / Max-Heap (`TopPerformersHeap`) — *Dean's Honor List*

* **Why it is used:** Extracts the top $k$ highest-GPA students in $O(n + k \log n)$ time without needing to sort the entire dataset repeatedly.

### 5. Sorting & Searching Algorithms

* **Merge Sort (on Linked List):** Chosen over Bubble/Selection sort for sorting the Doubly Linked List by **GPA** or **Name** because Merge Sort runs in deterministic $O(n \log n)$ time and requires no random-access indexing.
* **Selection / Bubble Sort (Educational Toggle):** Included as selectable sorting modes so users can benchmark $O(n^2)$ quadratic sorting against $O(n \log n)$ divide-and-conquer sorting on the 100-student dataset.
* **Binary Search & Linear Search:** Supports $O(\log n)$ ID lookups via the BST and $O(n)$ partial-string matching by student name or department.

## ⏱️ Time & Space Complexity Analysis

| Operation | Underlying Data Structure / Algorithm | Average Time Complexity | Worst-Case Time Complexity | Space Complexity |
| :--- | :--- | :---: | :---: | :---: |
| **Insert New Student** | Doubly Linked List + BST Insert | $O(\log n)$ | $O(n)$ | $O(1)$ |
| **Delete Student by ID** | BST Lookup + Doubly Linked List Unlink | $O(\log n)$ | $O(n)$ | $O(1)$ |
| **Search by University ID** | Binary Search Tree (BST) | $O(\log n)$ | $O(n)$ | $O(1)$ |
| **Search by Name / Dept** | Linear Traversal | $O(n)$ | $O(n)$ | $O(1)$ |
| **Sort by GPA / Name** | Linked List Merge Sort | $O(n \log n)$ | $O(n \log n)$ | $O(\log n)$ |
| **Sort by GPA (Benchmark)** | Bubble / Selection Sort | $O(n^2)$ | $O(n^2)$ | $O(1)$ |
| **Display Top $k$ Students** | Max-Heap (Priority Queue) | $O(n + k \log n)$ | $O(n + k \log n)$ | $O(n)$ |
| **Undo Last Modification** | Array/Node-based Stack (`pop`) | $O(1)$ | $O(1)$ | $O(1)$ |

## ⚙️ System Features & Menu Operations

```text
====================================================================
      INNOVATION UNIVERSITY - STUDENT MANAGEMENT SYSTEM (C++)
====================================================================
 [1] Add New Student Record          (Doubly Linked List + BST)
 [2] Search Student by ID            (O(log n) BST Search)
 [3] Search Student by Name / Major  (Linear String Search)
 [4] Update Student GPA / Details    (Pushes backup to Undo Stack)
 [5] Delete Student Record           (O(1) Pointer Unlink + Backup)
 [6] Undo Last Delete / Update       (LIFO Stack Pop)
 [7] Display All Students (By ID)    (BST In-Order Traversal)
 [8] Sort Students by GPA            (Merge Sort vs Selection Sort)
 [9] Show Dean's Honor List (Top 10) (Max-Heap Extraction)
 [10] Department Analytics & Stats   (Average GPA & Pass/Fail Count)
 [0] Exit & Free Heap Memory         (Destructor Cleanup)
====================================================================
```

## 🗂️ Student Record Schema

Each `StudentNode` in the C++ program uses `using namespace std;` and encapsulates the following fields:

```cpp
#include <iostream>
#include <string>

using namespace std;

struct Student {
    int id;                 // Unique 8-digit Innovation University ID (e.g., 25030001)
    string fullName;        // Student's Full Name
    string department;      // CS, AI, IS, SE, or CyberSec
    int academicYear;       // Year 1 to 4
    double gpa;             // Cumulative GPA (0.00 - 4.00)
    int completedCredits;   // Total credit hours earned
};
```

## 🛠️ Directory Structure & Compilation

```text
Innovation-University-SMS/
├── src/
│   ├── main.cpp              # Console UI & menu controller (using namespace std)
│   ├── DoublyLinkedList.h    # Custom Doubly Linked List & Merge Sort
│   ├── StudentBST.h          # Binary Search Tree for O(log n) ID lookup
│   ├── UndoStack.h           # LIFO Stack for state rollback
│   └── MaxHeap.h             # Priority Queue for top-GPA ranking
├── data/
│   └── students_100.csv      # 100-student seed dataset
└── README.md                 # Project documentation & embedded database
```

### Build & Run (G++ / Clang / MSVC)

```bash
g++ -std=c++17 -O2 src/main.cpp -o InnovationSMS
./InnovationSMS
```

## 📊 Embedded Student Database (100 Records)

Below is the complete **100-student database** pre-loaded into the Innovation University Student Management System for testing searching, sorting, heap extraction, and tree balancing algorithms.

| \# | University ID | Full Name | Department | Year | GPA | Credits |
| :--- | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | `25030001` | Ahmed Tarek Mansour | CS | 2 | 3.85 | 64 |
| 2 | `25030002` | Nourhan Adel El-Sayed | AI | 2 | 3.92 | 68 |
| 3 | `25030003` | Omar Khaled Farouk | SE | 3 | 3.41 | 96 |
| 4 | `25030004` | Mariam Youssef Hassan | CyberSec | 1 | 3.76 | 32 |
| 5 | `25030005` | Youssef Mahmoud Ibrahim | IS | 4 | 3.12 | 128 |
| 6 | `25030006` | Salma Hisham Mostafa | AI | 2 | 3.98 | 66 |
| 7 | `25030007` | Karim Wael Abdelrahman | CS | 3 | 2.89 | 90 |
| 8 | `25030008` | Habiba Ashraf Nabil | SE | 1 | 3.64 | 30 |
| 9 | `25030009` | Ziad Mohamed Samir | CyberSec | 4 | 3.55 | 130 |
| 10 | `25030010` | Jana Amr Soliman | CS | 2 | 3.71 | 62 |
| 11 | `25030011` | Mostafa Essam El-Din | IS | 3 | 2.74 | 88 |
| 12 | `25030012` | Farah Sherif Fouad | AI | 1 | 3.88 | 34 |
| 13 | `25030013` | Ali Hossam El-Masry | SE | 2 | 3.19 | 60 |
| 14 | `25030014` | Menna Walid Zaki | CS | 4 | 3.95 | 132 |
| 15 | `25030015` | Seif Ayman Hegazy | CyberSec | 3 | 3.33 | 94 |
| 16 | `25030016` | Laila Rami Darwish | IS | 1 | 3.47 | 30 |
| 17 | `25030017` | Hamza Sherif Kamel | AI | 4 | 3.69 | 126 |
| 18 | `25030018` | Malak Hazem Shawky | SE | 2 | 3.81 | 64 |
| 19 | `25030019` | Marwan Magdy Othman | CS | 3 | 2.95 | 92 |
| 20 | `25030020` | Roaa Tamer El-Shenawy | CyberSec | 2 | 3.62 | 62 |
| 21 | `25030021` | Eyad Bassem Radwan | AI | 1 | 3.50 | 32 |
| 22 | `25030022` | Nada Osama Barakat | IS | 4 | 3.78 | 129 |
| 23 | `25030023` | Yassin Hatem Salem | CS | 3 | 3.24 | 95 |
| 24 | `25030024` | Hagar Sameh Rizk | SE | 1 | 3.91 | 33 |
| 25 | `25030025` | Adham Nader El-Kady | CyberSec | 2 | 2.68 | 58 |
| 26 | `25030026` | Sara Maged Fathy | AI | 3 | 3.84 | 98 |
| 27 | `25030027` | Mahmoud Reda El-Gendy | IS | 2 | 3.05 | 60 |
| 28 | `25030028` | Reem Galal Metwally | CS | 4 | 3.67 | 131 |
| 29 | `25030029` | Belal Emad El-Sayed | SE | 3 | 3.42 | 93 |
| 30 | `25030030` | Dina Ashraf Hamdy | AI | 1 | 3.73 | 31 |
| 31 | `25030031` | Anas Khaled Fawzy | CyberSec | 4 | 3.18 | 125 |
| 32 | `25030032` | Yasmin Medhat Helmy | CS | 2 | 3.89 | 66 |
| 33 | `25030033` | Moaz Wael El-Shazly | IS | 1 | 2.82 | 28 |
| 34 | `25030034` | Rawan Hossam Lotfy | SE | 4 | 3.94 | 134 |
| 35 | `25030035` | Tarek Saeed El-Banna | AI | 2 | 3.37 | 62 |
| 36 | `25030036` | Mayar Ehab Sabry | CS | 3 | 3.59 | 96 |
| 37 | `25030037` | Yehia Gamal Abdelaziz | CyberSec | 1 | 3.11 | 30 |
| 38 | `25030038` | Farah Hesham Allam | IS | 3 | 3.46 | 94 |
| 39 | `25030039` | Amr Mohamed El-Wakeel | SE | 2 | 2.91 | 59 |
| 40 | `25030040` | Salma Yasser El-Hadidy | AI | 4 | 3.97 | 133 |
| 41 | `25030041` | Mazen Sherif Tawfik | CS | 1 | 3.66 | 32 |
| 42 | `25030042` | Aya Mahmoud Ezzat | CyberSec | 3 | 3.79 | 97 |
| 43 | `25030043` | Kareem Tarek Shalaby | IS | 2 | 3.15 | 61 |
| 44 | `25030044` | Zeina Ahmed El-Mallah | SE | 4 | 3.83 | 130 |
| 45 | `25030045` | Fares Hany El-Gohary | AI | 3 | 3.28 | 91 |
| 46 | `25030046` | Noor El-Din Waleed | CS | 2 | 3.52 | 64 |
| 47 | `25030047` | Mariam Ashraf Ragab | IS | 1 | 3.70 | 31 |
| 48 | `25030048` | Hazem Adel El-Sisi | CyberSec | 4 | 2.99 | 124 |
| 49 | `25030049` | Lamar Sameh El-Naggar | AI | 2 | 3.90 | 67 |
| 50 | `25030050` | Youssef Nabil El-Kholy | SE | 3 | 3.44 | 95 |
| 51 | `25030051` | Shahd Hossam El-Din | CS | 1 | 3.82 | 33 |
| 52 | `25030052` | Omar Magdy El-Sawy | IS | 4 | 3.21 | 127 |
| 53 | `25030053` | Habiba Tamer Ghanem | AI | 3 | 3.75 | 96 |
| 54 | `25030054` | Ziad Ayman El-Hennawy | CyberSec | 2 | 3.08 | 60 |
| 55 | `25030055` | Jana Khaled El-Sharkawy | SE | 1 | 3.61 | 30 |
| 56 | `25030056` | Mostafa Rami Abaza | CS | 4 | 3.87 | 132 |
| 57 | `25030057` | Malak Hatem El-Badry | AI | 2 | 3.93 | 68 |
| 58 | `25030058` | Ali Osama El-Tawil | IS | 3 | 2.79 | 89 |
| 59 | `25030059` | Menna Essam El-Feki | CyberSec | 1 | 3.54 | 32 |
| 60 | `25030060` | Seif Bassem El-Daly | SE | 4 | 3.39 | 128 |
| 61 | `25030061` | Laila Nader El-Sebaey | CS | 3 | 3.68 | 97 |
| 62 | `25030062` | Hamza Maged El-Khatib | AI | 1 | 3.48 | 31 |
| 63 | `25030063` | Roaa Galal El-Baz | IS | 2 | 3.14 | 61 |
| 64 | `25030064` | Marwan Emad El-Attar | CyberSec | 4 | 3.72 | 130 |
| 65 | `25030065` | Eyad Reda El-Gharib | SE | 2 | 2.86 | 58 |
| 66 | `25030066` | Nada Medhat El-Zayat | CS | 3 | 3.80 | 98 |
| 67 | `25030067` | Yassin Saeed El-Shafei | AI | 4 | 3.96 | 134 |
| 68 | `25030068` | Hagar Ehab El-Mofty | IS | 1 | 3.31 | 30 |
| 69 | `25030069` | Adham Hesham El-Haddad | CyberSec | 3 | 3.49 | 94 |
| 70 | `25030070` | Sara Yasser El-Mogy | SE | 2 | 3.65 | 63 |
| 71 | `25030071` | Mahmoud Gamal El-Ansary | CS | 1 | 3.02 | 29 |
| 72 | `25030072` | Reem Hany El-Gazzar | AI | 3 | 3.86 | 97 |
| 73 | `25030073` | Belal Waleed El-Kashef | IS | 4 | 3.27 | 126 |
| 74 | `25030074` | Dina Adel El-Sherif | CyberSec | 2 | 3.58 | 64 |
| 75 | `25030075` | Anas Sameh El-Sayyad | SE | 1 | 3.40 | 32 |
| 76 | `25030076` | Yasmin Nabil El-Rifai | CS | 4 | 3.91 | 131 |
| 77 | `25030077` | Moaz Hossam El-Mahdy | AI | 2 | 3.17 | 60 |
| 78 | `25030078` | Rawan Magdy El-Kordy | IS | 3 | 3.53 | 95 |
| 79 | `25030079` | Tarek Tamer El-Kholy | CyberSec | 1 | 2.94 | 28 |
| 80 | `25030080` | Mayar Ayman El-Beheiry | SE | 3 | 3.74 | 96 |
| 81 | `25030081` | Yehia Khaled El-Sakka | CS | 2 | 3.35 | 62 |
| 82 | `25030082` | Farah Rami El-Gohary | AI | 4 | 3.99 | 135 |
| 83 | `25030083` | Amr Hatem El-Menshawy | IS | 1 | 3.10 | 30 |
| 84 | `25030084` | Salma Osama El-Sabbagh | CyberSec | 3 | 3.63 | 94 |
| 85 | `25030085` | Mazen Essam El-Deeb | SE | 2 | 3.22 | 61 |
| 86 | `25030086` | Aya Bassem El-Sisi | CS | 4 | 3.77 | 129 |
| 87 | `25030087` | Kareem Nader El-Sharif | AI | 1 | 3.56 | 32 |
| 88 | `25030088` | Zeina Maged El-Hady | IS | 3 | 3.43 | 93 |
| 89 | `25030089` | Fares Galal El-Kady | CyberSec | 2 | 2.88 | 59 |
| 90 | `25030090` | Noor Emad El-Shazly | SE | 4 | 3.84 | 131 |
| 91 | `25030091` | Mariam Reda El-Masry | CS | 2 | 3.69 | 65 |
| 92 | `25030092` | Hazem Medhat El-Banna | AI | 3 | 3.32 | 92 |
| 93 | `25030093` | Lamar Saeed El-Shenawy | IS | 1 | 3.51 | 31 |
| 94 | `25030094` | Youssef Ehab El-Wakeel | CyberSec | 4 | 3.60 | 128 |
| 95 | `25030095` | Shahd Hesham El-Hadidy | SE | 2 | 3.88 | 66 |
| 96 | `25030096` | Omar Yasser El-Mallah | CS | 3 | 3.16 | 91 |
| 97 | `25030097` | Habiba Gamal El-Naggar | AI | 1 | 3.73 | 33 |
| 98 | `25030098` | Ziad Hany El-Kholy | IS | 4 | 3.29 | 127 |
| 99 | `25030099` | Jana Waleed El-Sawy | CyberSec | 2 | 3.67 | 64 |
| 100 | `25030100` | Mostafa Adel El-Gendy | CS | 4 | 3.95 | 134 |