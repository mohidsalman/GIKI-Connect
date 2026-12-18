// Stack.h
// Array-based stack (LIFO). Used for: undo of deleted posts (F4).
// The last post deleted is the first one restored.
//
// top always points one past the last element.
// push / pop / peek are O(1) (push is amortised O(1) because the array doubles when full).
#ifndef STACK_H
#define STACK_H

template <typename T>
class Stack {
private:
    T*  items;
    int top;        // number of elements = index of next free slot
    int capacity;

    void grow() {
        int newCapacity = capacity * 2;
        T* bigger = new T[newCapacity];
        for (int i = 0; i < top; i++) bigger[i] = items[i];
        delete[] items;
        items = bigger;
        capacity = newCapacity;
    }

    // A stack owns a raw block; copying it would double-free, so forbid copies.
    Stack(const Stack&);
    Stack& operator=(const Stack&);

public:
    Stack(int initialCapacity = 8) : items(nullptr), top(0), capacity(initialCapacity) {
        items = new T[capacity];
    }
    ~Stack() { delete[] items; }

    void push(const T& value) {          // O(1) amortised
        if (top == capacity) grow();
        items[top++] = value;
    }

    bool pop(T& out) {                   // O(1). Returns false if empty.
        if (top == 0) return false;
        out = items[--top];
        return true;
    }

    bool peek(T& out) const {            // O(1)
        if (top == 0) return false;
        out = items[top - 1];
        return true;
    }

    bool isEmpty() const { return top == 0; }
    int  size()    const { return top; }

    // Look at element i from the bottom (0 = oldest). Used only for cleanup.
    T& at(int i) { return items[i]; }
    void clear() { top = 0; }
};

#endif
