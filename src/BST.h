// BST.h
// Binary search tree keyed by username. Used for: user search and listing (F6).
//
// Rule: every key in a node's left subtree is smaller, every key in the right is larger.
// Search / insert / remove follow one root-to-leaf path: O(h) where h is the height.
// h is O(log n) on average for random insert order, O(n) worst case (sorted inserts
// make the tree a linked list). In-order traversal (left, node, right) visits keys
// in sorted order, in O(n).
#ifndef BST_H
#define BST_H

#include <string>
#include "DynamicArray.h"

class TreeNode {
public:
    std::string username;
    int         userId;
    TreeNode*   left;
    TreeNode*   right;

    TreeNode(const std::string& name, int id) : username(name), userId(id), left(nullptr), right(nullptr) {}
    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

class BST {
private:
    TreeNode* root;
    int count;

    // Recursive helpers. Each returns the (possibly new) root of the subtree it was given.
    TreeNode* insertRec(TreeNode* node, const std::string& name, int id, bool& inserted);
    TreeNode* removeRec(TreeNode* node, const std::string& name, bool& removed);
    TreeNode* findMin(TreeNode* node) const;
    void inOrderRec(TreeNode* node, DynamicArray<int>& out) const;
    int  heightRec(TreeNode* node) const;
    void destroyRec(TreeNode* node);

    BST(const BST&);
    BST& operator=(const BST&);

public:
    BST() : root(nullptr), count(0) {}
    ~BST() { destroyRec(root); }

    bool insert(const std::string& name, int id);
    bool remove(const std::string& name);
    bool search(const std::string& name, int& idOut, int& stepsOut) const;  // iterative
    void inOrder(DynamicArray<int>& out) const;   // user IDs, alphabetical by username
    int  height() const { return heightRec(root); }
    int  size()   const { return count; }
};

#endif
