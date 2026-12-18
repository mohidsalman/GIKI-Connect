// LinkedQueue.h
// Queue (FIFO) built from a singly linked list. Used for: incoming friend requests (F2).
// Requests are handled in the order they arrived: enqueue at the rear, dequeue at the front.
//
// We keep both a front and a rear pointer, so enqueue and dequeue are both O(1).
#ifndef LINKED_QUEUE_H
#define LINKED_QUEUE_H

template <typename T>
class QueueNode {
public:
    T          value;
    QueueNode* next;

    QueueNode(const T& v) : value(v), next(nullptr) {}
    T getValue() const { return value; }
};

template <typename T>
class LinkedQueue {
private:
    QueueNode<T>* front;
    QueueNode<T>* rear;
    int count;

    LinkedQueue(const LinkedQueue&);
    LinkedQueue& operator=(const LinkedQueue&);

public:
    LinkedQueue() : front(nullptr), rear(nullptr), count(0) {}
    ~LinkedQueue() { clear(); }

    // Add at the rear. O(1)
    void enqueue(const T& value) {
        QueueNode<T>* node = new QueueNode<T>(value);
        if (rear == nullptr) {          // empty queue: node is both front and rear
            front = rear = node;
        } else {
            rear->next = node;
            rear = node;
        }
        count++;
    }

    // Remove from the front. O(1). Returns false if empty.
    bool dequeue(T& out) {
        if (front == nullptr) return false;
        QueueNode<T>* old = front;
        out = old->value;
        front = front->next;
        if (front == nullptr) rear = nullptr;   // queue became empty
        delete old;
        count--;
        return true;
    }

    // Look at the front without removing it. O(1)
    bool peek(T& out) const {
        if (front == nullptr) return false;
        out = front->value;
        return true;
    }

    // Linear search. O(k) for k queued items. Used to stop duplicate requests.
    bool contains(const T& value) const {
        for (QueueNode<T>* cur = front; cur != nullptr; cur = cur->next)
            if (cur->value == value) return true;
        return false;
    }

    // Remove every node holding value (cancelling a request, or deleting a user). O(k)
    int removeAll(const T& value) {
        int removed = 0;
        QueueNode<T>* prev = nullptr;
        QueueNode<T>* cur = front;
        while (cur != nullptr) {
            if (cur->value == value) {
                QueueNode<T>* doomed = cur;
                if (prev == nullptr) front = cur->next;
                else prev->next = cur->next;
                if (doomed == rear) rear = prev;
                cur = cur->next;
                delete doomed;
                count--;
                removed++;
            } else {
                prev = cur;
                cur = cur->next;
            }
        }
        return removed;
    }

    // Read-only walk from front to rear, for saving to file and listing.
    QueueNode<T>* getFront() const { return front; }

    void clear() {
        T dummy;
        while (dequeue(dummy)) {}
    }

    bool isEmpty() const { return count == 0; }
    int  size()    const { return count; }
};

#endif
