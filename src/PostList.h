// PostList.h
// Doubly linked list of one user's posts (F4).
// head = newest post, tail = oldest post. Every node knows both neighbours,
// so the user can walk newest -> oldest (next) and back again (prev).
//
// Add newest: O(1). Unlink a node we already hold: O(1). Find by ID: O(k).
// The list owns its Post objects; detach() hands a post back without deleting it
// (that is how a deleted post moves onto the undo stack).
#ifndef POST_LIST_H
#define POST_LIST_H

#include "Models.h"

class PostNode {
public:
    Post*     post;
    PostNode* prev;   // newer post
    PostNode* next;   // older post

    PostNode(Post* p) : post(p), prev(nullptr), next(nullptr) {}
    bool isNewest() const { return prev == nullptr; }
    bool isOldest() const { return next == nullptr; }
};

class PostList {
private:
    PostNode* head;   // newest
    PostNode* tail;   // oldest
    int count;

    PostList(const PostList&);
    PostList& operator=(const PostList&);

public:
    PostList() : head(nullptr), tail(nullptr), count(0) {}
    ~PostList();

    void      pushFront(Post* p);          // O(1): a brand-new post is always the newest
    void      insertByTime(Post* p);       // O(k): keeps newest-first order (loading, undo)
    PostNode* findById(int postId) const;  // O(k)
    Post*     detach(PostNode* node);      // O(1): unlink node, return its post
    bool      deleteById(int postId);      // O(k): find, unlink and free the post

    PostNode* getHead() const { return head; }
    PostNode* getTail() const { return tail; }
    int  size()    const { return count; }
    bool isEmpty() const { return count == 0; }
};

#endif
