#ifndef UNDO_STACK_H
#define UNDO_STACK_H

#include "Student.h"

using namespace std;

// ---------------------------------------------------------------------------
// UndoStack
//   LIFO history of mutating operations. Each entry stores enough state to
//   reverse a DELETE (re-insert the record) or an UPDATE (restore the prior
//   snapshot). Node-based so depth is bounded only by heap memory.
// ---------------------------------------------------------------------------
enum class ActionType { DELETE_STUDENT, UPDATE_STUDENT };

struct UndoAction {
    ActionType type;
    Student snapshot; // DELETE: the removed record; UPDATE: the pre-edit record
};

class UndoStack {
private:
    struct Node {
        UndoAction action;
        Node* next;
        explicit Node(const UndoAction& a) : action(a), next(nullptr) {}
    };

    Node* topNode;
    int count;

public:
    UndoStack() : topNode(nullptr), count(0) {}
    ~UndoStack() { clear(); }

    bool empty() const { return topNode == nullptr; }
    int size() const { return count; }

    // Record a reversible action — O(1).
    void push(const UndoAction& action) {
        Node* node = new Node(action);
        node->next = topNode;
        topNode = node;
        ++count;
    }

    // Retrieve and remove the most recent action — O(1).
    bool pop(UndoAction& out) {
        if (!topNode) return false;
        Node* node = topNode;
        out = node->action;
        topNode = node->next;
        delete node;
        --count;
        return true;
    }

    void clear() {
        while (topNode) {
            Node* nxt = topNode->next;
            delete topNode;
            topNode = nxt;
        }
        count = 0;
    }
};

#endif // UNDO_STACK_H
