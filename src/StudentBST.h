#ifndef STUDENT_BST_H
#define STUDENT_BST_H

#include "Student.h"
#include <iostream>

using namespace std;

// ---------------------------------------------------------------------------
// StudentBST
//   Secondary index keyed by University_ID giving O(log n) average lookups
//   and a sorted in-order traversal without touching the linked list.
// ---------------------------------------------------------------------------
class StudentBST {
private:
    struct TreeNode {
        Student data;
        TreeNode* left;
        TreeNode* right;
        explicit TreeNode(const Student& s) : data(s), left(nullptr), right(nullptr) {}
    };

    TreeNode* root;
    int count;

    TreeNode* insertRec(TreeNode* node, const Student& s) {
        if (!node) { ++count; return new TreeNode(s); }
        if (s.id < node->data.id)      node->left  = insertRec(node->left, s);
        else if (s.id > node->data.id) node->right = insertRec(node->right, s);
        else                           node->data  = s; // overwrite duplicate ID
        return node;
    }

    TreeNode* findMin(TreeNode* node) const {
        while (node && node->left) node = node->left;
        return node;
    }

    TreeNode* removeRec(TreeNode* node, int id, bool& removed) {
        if (!node) return nullptr;
        if (id < node->data.id) {
            node->left = removeRec(node->left, id, removed);
        } else if (id > node->data.id) {
            node->right = removeRec(node->right, id, removed);
        } else {
            removed = true;
            if (!node->left) {
                TreeNode* r = node->right;
                delete node;
                return r;
            }
            if (!node->right) {
                TreeNode* l = node->left;
                delete node;
                return l;
            }
            TreeNode* succ = findMin(node->right);
            node->data = succ->data;
            bool dummy = false;
            node->right = removeRec(node->right, succ->data.id, dummy);
        }
        return node;
    }

    const Student* searchRec(TreeNode* node, int id) const {
        while (node) {
            if (id == node->data.id) return &node->data;
            node = (id < node->data.id) ? node->left : node->right;
        }
        return nullptr;
    }

    void inOrderRec(TreeNode* node, void (*visit)(const Student&)) const {
        if (!node) return;
        inOrderRec(node->left, visit);
        visit(node->data);
        inOrderRec(node->right, visit);
    }

    void destroy(TreeNode* node) {
        if (!node) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    StudentBST() : root(nullptr), count(0) {}
    ~StudentBST() { destroy(root); }

    int size() const { return count; }

    void insert(const Student& s) { root = insertRec(root, s); }

    bool remove(int id) {
        bool removed = false;
        root = removeRec(root, id, removed);
        if (removed) --count;
        return removed;
    }

    // O(log n) average lookup by University ID.
    const Student* search(int id) const { return searchRec(root, id); }

    // Ascending-by-ID traversal.
    void inOrder(void (*visit)(const Student&)) const { inOrderRec(root, visit); }

    void clear() { destroy(root); root = nullptr; count = 0; }
};

#endif // STUDENT_BST_H
