#ifndef MAX_HEAP_H
#define MAX_HEAP_H

#include "Student.h"

using namespace std;

// ---------------------------------------------------------------------------
// TopPerformersHeap
//   Max-heap keyed by GPA. Building from an array is O(n); each extraction is
//   O(log n), so pulling the top k costs O(n + k log n) — cheaper than a full
//   sort when only the Dean's Honor List is needed.
// ---------------------------------------------------------------------------
class TopPerformersHeap {
private:
    Student* heap;
    int capacity;
    int heapSize;

    static int parent(int i) { return (i - 1) / 2; }
    static int left(int i)   { return 2 * i + 1; }
    static int right(int i)  { return 2 * i + 2; }

    void siftDown(int i) {
        while (true) {
            int largest = i;
            int l = left(i), r = right(i);
            if (l < heapSize && heap[l].gpa > heap[largest].gpa) largest = l;
            if (r < heapSize && heap[r].gpa > heap[largest].gpa) largest = r;
            if (largest == i) break;
            swap(heap[i], heap[largest]);
            i = largest;
        }
    }

public:
    // Heapify the supplied array in O(n).
    TopPerformersHeap(const Student* data, int n) {
        capacity = (n > 0) ? n : 1;
        heap = new Student[capacity];
        heapSize = n;
        for (int i = 0; i < n; ++i) heap[i] = data[i];
        for (int i = n / 2 - 1; i >= 0; --i) siftDown(i);
    }

    ~TopPerformersHeap() { delete[] heap; }

    bool empty() const { return heapSize == 0; }

    // Remove and return the highest-GPA student — O(log n).
    Student extractMax() {
        Student top = heap[0];
        heap[0] = heap[heapSize - 1];
        --heapSize;
        if (heapSize > 0) siftDown(0);
        return top;
    }
};

#endif // MAX_HEAP_H
