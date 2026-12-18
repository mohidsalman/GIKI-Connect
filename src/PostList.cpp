// PostList.cpp
#include "PostList.h"

PostList::~PostList() {
    PostNode* cur = head;
    while (cur != nullptr) {
        PostNode* next = cur->next;
        delete cur->post;
        delete cur;
        cur = next;
    }
}

void PostList::pushFront(Post* p) {
    PostNode* node = new PostNode(p);
    node->next = head;
    if (head != nullptr) head->prev = node;
    else tail = node;                       // list was empty
    head = node;
    count++;
}

// Walk from the newest until we find a post that is not newer than p, and put p
// in front of it. Ties keep the higher post ID first.
void PostList::insertByTime(Post* p) {
    PostNode* cur = head;
    while (cur != nullptr &&
           (cur->post->timestamp > p->timestamp ||
            (cur->post->timestamp == p->timestamp && cur->post->id > p->id)))
        cur = cur->next;

    if (cur == head) { pushFront(p); return; }

    PostNode* node = new PostNode(p);
    if (cur == nullptr) {                   // older than everything: append at the tail
        node->prev = tail;
        tail->next = node;
        tail = node;
    } else {                                // insert between cur->prev and cur
        node->prev = cur->prev;
        node->next = cur;
        cur->prev->next = node;
        cur->prev = node;
    }
    count++;
}

PostNode* PostList::findById(int postId) const {
    for (PostNode* cur = head; cur != nullptr; cur = cur->next)
        if (cur->post->id == postId) return cur;
    return nullptr;
}

// Because the node has prev and next pointers we can unlink it without searching.
Post* PostList::detach(PostNode* node) {
    if (node == nullptr) return nullptr;
    if (node->prev != nullptr) node->prev->next = node->next;
    else head = node->next;
    if (node->next != nullptr) node->next->prev = node->prev;
    else tail = node->prev;

    Post* p = node->post;
    delete node;
    count--;
    return p;
}

bool PostList::deleteById(int postId) {
    PostNode* node = findById(postId);
    if (node == nullptr) return false;
    delete detach(node);
    return true;
}
