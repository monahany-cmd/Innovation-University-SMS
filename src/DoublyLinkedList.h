#ifndef DOUBLY_LINKED_LIST_H
#define DOUBLY_LINKED_LIST_H

#include "Student.h"
#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// ---------------------------------------------------------------------------
// StudentDoublyLinkedList
//   Primary dynamic storage. Heap-allocated nodes with next/prev pointers.
//   Provides O(1) unlink once a node is located, bidirectional traversal,
//   and three sorting modes (Merge Sort, Selection Sort, Bubble Sort).
// ---------------------------------------------------------------------------
class StudentDoublyLinkedList {
public:
    struct Node {
        Student data;
        Node* next;
        Node* prev;
        explicit Node(const Student& s) : data(s), next(nullptr), prev(nullptr) {}
    };

private:
    Node* head;
    Node* tail;
    int count;

    // ----- Merge Sort helpers (operating directly on the linked list) -----

    // Splits a chain into two halves and returns the head of the second half.
    static Node* split(Node* start) {
        Node* slow = start;
        Node* fast = start->next;
        while (fast && fast->next) {
            slow = slow->next;
            fast = fast->next->next;
        }
        Node* secondHalf = slow->next;
        slow->next = nullptr;
        if (secondHalf) secondHalf->prev = nullptr;
        return secondHalf;
    }

    // Comparator returns true when 'a' should come before 'b'.
    static bool lessThan(const Student& a, const Student& b,
                         const string& key, bool ascending) {
        bool result;
        if (key == "name")
            result = a.fullName < b.fullName;
        else // default: gpa
            result = a.gpa < b.gpa;
        return ascending ? result : !result;
    }

    static Node* merge(Node* a, Node* b, const string& key, bool ascending) {
        if (!a) return b;
        if (!b) return a;

        Node* result;
        if (lessThan(a->data, b->data, key, ascending)) {
            result = a;
            result->next = merge(a->next, b, key, ascending);
            result->next->prev = result;
            result->prev = nullptr;
        } else {
            result = b;
            result->next = merge(a, b->next, key, ascending);
            result->next->prev = result;
            result->prev = nullptr;
        }
        return result;
    }

    static Node* mergeSort(Node* start, const string& key, bool ascending) {
        if (!start || !start->next) return start;
        Node* second = split(start);
        start = mergeSort(start, key, ascending);
        second = mergeSort(second, key, ascending);
        return merge(start, second, key, ascending);
    }

    void relinkTail() {
        tail = head;
        if (!tail) return;
        while (tail->next) tail = tail->next;
    }

public:
    StudentDoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~StudentDoublyLinkedList() { clear(); }

    void clear() {
        Node* cur = head;
        while (cur) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = tail = nullptr;
        count = 0;
    }

    bool empty() const { return head == nullptr; }
    int size() const { return count; }
    Node* front() const { return head; }
    Node* back() const { return tail; }

    // Append to the tail — O(1).
    void insert(const Student& s) {
        Node* node = new Node(s);
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        ++count;
    }

    // Locate a node by University ID — O(n) linear scan.
    Node* findById(int id) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->data.id == id) return cur;
        return nullptr;
    }

    // Unlink a known node — O(1) pointer surgery.
    bool removeNode(Node* node) {
        if (!node) return false;
        if (node->prev) node->prev->next = node->next;
        else head = node->next;

        if (node->next) node->next->prev = node->prev;
        else tail = node->prev;

        delete node;
        --count;
        return true;
    }

    // Remove by ID: O(n) to locate + O(1) to unlink. Returns deleted record.
    bool removeById(int id, Student& removedOut) {
        Node* node = findById(id);
        if (!node) return false;
        removedOut = node->data;
        return removeNode(node);
    }

    // Partial, case-insensitive match on name or department — O(n).
    void searchByText(const string& query, void (*visit)(const Student&)) const {
        string q = toLower(query);
        for (Node* cur = head; cur; cur = cur->next) {
            if (toLower(cur->data.fullName).find(q) != string::npos ||
                toLower(cur->data.department).find(q) != string::npos) {
                visit(cur->data);
            }
        }
    }

    static string toLower(const string& s) {
        string out = s;
        transform(out.begin(), out.end(), out.begin(),
                  [](unsigned char c) { return tolower(c); });
        return out;
    }

    // --------------------------- Sorting modes ---------------------------

    // Deterministic O(n log n), no random access needed — ideal for lists.
    void mergeSortBy(const string& key, bool ascending) {
        head = mergeSort(head, key, ascending);
        if (head) head->prev = nullptr;
        relinkTail();
    }

    // Educational O(n^2) benchmark comparator.
    void selectionSortBy(const string& key, bool ascending) {
        for (Node* i = head; i; i = i->next) {
            Node* chosen = i;
            for (Node* j = i->next; j; j = j->next)
                if (lessThan(j->data, chosen->data, key, ascending))
                    chosen = j;
            if (chosen != i) swap(i->data, chosen->data);
        }
    }

    // Educational O(n^2) benchmark comparator.
    void bubbleSortBy(const string& key, bool ascending) {
        if (!head) return;
        bool swapped = true;
        while (swapped) {
            swapped = false;
            for (Node* cur = head; cur->next; cur = cur->next) {
                if (lessThan(cur->next->data, cur->data, key, ascending)) {
                    swap(cur->data, cur->next->data);
                    swapped = true;
                }
            }
        }
    }

    // Copy all records into a caller-managed array. Returns element count.
    int toArray(Student* out) const {
        int i = 0;
        for (Node* cur = head; cur; cur = cur->next) out[i++] = cur->data;
        return i;
    }
};

#endif // DOUBLY_LINKED_LIST_H
