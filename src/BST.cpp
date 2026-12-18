// BST.cpp
#include "BST.h"

TreeNode* BST::insertRec(TreeNode* node, const std::string& name, int id, bool& inserted) {
    if (node == nullptr) {                 // found the empty spot: hang the new node here
        inserted = true;
        return new TreeNode(name, id);
    }
    if (name < node->username)
        node->left = insertRec(node->left, name, id, inserted);
    else if (name > node->username)
        node->right = insertRec(node->right, name, id, inserted);
    // equal: duplicate, do nothing
    return node;
}

bool BST::insert(const std::string& name, int id) {
    bool inserted = false;
    root = insertRec(root, name, id, inserted);
    if (inserted) count++;
    return inserted;
}

TreeNode* BST::findMin(TreeNode* node) const {
    while (node != nullptr && node->left != nullptr) node = node->left;
    return node;
}

// Three cases for deletion:
//  1. leaf: just remove it
//  2. one child: replace the node by that child
//  3. two children: copy the in-order successor (smallest key in the right subtree)
//     into this node, then delete the successor from the right subtree.
TreeNode* BST::removeRec(TreeNode* node, const std::string& name, bool& removed) {
    if (node == nullptr) return nullptr;

    if (name < node->username) {
        node->left = removeRec(node->left, name, removed);
    } else if (name > node->username) {
        node->right = removeRec(node->right, name, removed);
    } else {
        removed = true;
        if (node->left == nullptr) {              // cases 1 and 2
            TreeNode* child = node->right;
            delete node;
            return child;
        }
        if (node->right == nullptr) {             // case 2
            TreeNode* child = node->left;
            delete node;
            return child;
        }
        TreeNode* successor = findMin(node->right);   // case 3
        node->username = successor->username;
        node->userId   = successor->userId;
        bool ignored = false;
        node->right = removeRec(node->right, successor->username, ignored);
    }
    return node;
}

bool BST::remove(const std::string& name) {
    bool removed = false;
    root = removeRec(root, name, removed);
    if (removed) count--;
    return removed;
}

// Iterative search: go left if smaller, right if larger. stepsOut counts nodes visited,
// so we can show in the viva that it is about log2(n) for a balanced-ish tree.
bool BST::search(const std::string& name, int& idOut, int& stepsOut) const {
    stepsOut = 0;
    TreeNode* cur = root;
    while (cur != nullptr) {
        stepsOut++;
        if (name == cur->username) {
            idOut = cur->userId;
            return true;
        }
        cur = (name < cur->username) ? cur->left : cur->right;
    }
    return false;
}

// Recursive in-order traversal: left subtree, this node, right subtree => sorted order.
void BST::inOrderRec(TreeNode* node, DynamicArray<int>& out) const {
    if (node == nullptr) return;          // base case
    inOrderRec(node->left, out);
    out.pushBack(node->userId);
    inOrderRec(node->right, out);
}

void BST::inOrder(DynamicArray<int>& out) const {
    out.clear();
    inOrderRec(root, out);
}

int BST::heightRec(TreeNode* node) const {
    if (node == nullptr) return 0;
    int l = heightRec(node->left);
    int r = heightRec(node->right);
    return 1 + (l > r ? l : r);
}

// Post-order delete: children first, then the node.
void BST::destroyRec(TreeNode* node) {
    if (node == nullptr) return;
    destroyRec(node->left);
    destroyRec(node->right);
    delete node;
}
