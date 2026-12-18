// ArrayQueue.h
// Queue (FIFO) built on a circular array. Used for: each user's message inbox (F7).
// Messages are read oldest first, in the order they arrived.
//
// front = index of the oldest element. The rear is (front + count) % capacity.
// Indices wrap around the end of the array, so dequeue never shifts elements: O(1).
// When the array is full we double it and unroll the circle into the new block.
#ifndef ARRAY_QUEUE_H
#define ARRAY_QUEUE_H

template <typename T>
class ArrayQueue {
private:
    T*  items;
    int front;
    int count;
    int capacity;

    void grow() {
        int newCapacity = capacity * 2;
        T* bigger = new T[newCapacity];
        for (int i = 0; i < count; i++)
            bigger[i] = items[(front + i) % capacity];   // unroll: oldest goes to index 0
        delete[] items;
        items = bigger;
        front = 0;
        capacity = newCapacity;
    }

    ArrayQueue(const ArrayQueue&);
    ArrayQueue& operator=(const ArrayQueue&);

public:
    ArrayQueue(int initialCapacity = 4) : items(nullptr), front(0), count(0), capacity(initialCapacity) {
        items = new T[capacity];
    }
    ~ArrayQueue() { delete[] items; }

    void enqueue(const T& value) {              // O(1) amortised
        if (count == capacity) grow();
        int rear = (front + count) % capacity;
        items[rear] = value;
        count++;
    }

    bool dequeue(T& out) {                      // O(1)
        if (count == 0) return false;
        out = items[front];
        front = (front + 1) % capacity;
        count--;
        return true;
    }

    bool peek(T& out) const {                   // O(1)
        if (count == 0) return false;
        out = items[front];
        return true;
    }

    // i-th element counting from the front (0 = oldest). O(1). Used for saving.
    T& at(int i) { return items[(front + i) % capacity]; }

    bool isEmpty() const { return count == 0; }
    int  size()    const { return count; }
};

#endif
