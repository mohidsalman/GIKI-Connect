// DynamicArray.h
// A growable array (our own version of std::vector).
// Used for: the collected news feed (F5), the user table indexed by ID,
// temporary lists (friend names, suggestion candidates, BFS parent arrays).
//
// Growth strategy: when full, allocate an array twice as big and copy.
// That makes push_back O(1) amortised: n pushes cost about 2n copies in total.
#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

template <typename T>
class DynamicArray {
private:
    T*  data;
    int count;      // how many elements are in use
    int capacity;   // how many elements fit before we must grow

    // Allocate a bigger block and copy the old elements across. O(n)
    void grow(int newCapacity) {
        T* bigger = new T[newCapacity];
        for (int i = 0; i < count; i++) bigger[i] = data[i];
        delete[] data;
        data = bigger;
        capacity = newCapacity;
    }

public:
    DynamicArray(int initialCapacity = 8)
        : data(nullptr), count(0), capacity(initialCapacity < 1 ? 1 : initialCapacity) {
        data = new T[capacity];
    }

    // Rule of three: deep copy so two arrays never share one block.
    DynamicArray(const DynamicArray& other) : data(nullptr), count(other.count), capacity(other.capacity) {
        data = new T[capacity];
        for (int i = 0; i < count; i++) data[i] = other.data[i];
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) return *this;
        delete[] data;
        count = other.count;
        capacity = other.capacity;
        data = new T[capacity];
        for (int i = 0; i < count; i++) data[i] = other.data[i];
        return *this;
    }

    ~DynamicArray() { delete[] data; }

    // Add to the end. O(1) amortised, O(n) on the push that triggers a grow.
    void pushBack(const T& value) {
        if (count == capacity) grow(capacity * 2);
        data[count++] = value;
    }

    // Remove the element at index i, shifting the rest left. O(n)
    void removeAt(int i) {
        if (i < 0 || i >= count) return;
        for (int j = i; j < count - 1; j++) data[j] = data[j + 1];
        count--;
    }

    // Make the array hold exactly n copies of value. O(n)
    void assign(int n, const T& value) {
        if (n > capacity) {
            delete[] data;
            capacity = n;
            data = new T[capacity];
        }
        count = n;
        for (int i = 0; i < n; i++) data[i] = value;
    }

    // Grow (filling with value) so that index n-1 is valid. Used when IDs grow.
    void ensureSize(int n, const T& value) {
        if (n <= count) return;
        if (n > capacity) {
            int newCap = capacity;
            while (newCap < n) newCap *= 2;
            grow(newCap);
        }
        for (int i = count; i < n; i++) data[i] = value;
        count = n;
    }

    T&       operator[](int i)       { return data[i]; }   // O(1)
    const T& operator[](int i) const { return data[i]; }   // O(1)

    int  size()    const { return count; }
    bool isEmpty() const { return count == 0; }
    void clear()         { count = 0; }

    // Raw pointer, so the sorting functions can work on the block directly.
    T* raw() { return data; }
};

#endif
