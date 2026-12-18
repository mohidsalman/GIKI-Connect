// Sorting.h
// Our own sorting and searching algorithms.
//
//  insertionSort - short lists: friend names (F2) and suggestion ranking (F3).
//                  O(n^2) worst case but very fast for small n, and stable.
//  mergeSort     - the news feed (F5). Recursive divide and conquer, O(n log n) always, stable.
//  binary search - jump to a time in the sorted feed (F5). O(log n).
//
// "before(a, b)" is a comparison function that returns true when a must come before b.
// Passing it in lets one sort routine order by name, by mutual count, or by time.
#ifndef SORTING_H
#define SORTING_H

#include "Models.h"

// ---------- Insertion sort ----------
// Grow a sorted prefix a[0..i-1]. Take a[i] and shift bigger elements right until
// its place is found. Best case (already sorted) O(n), worst case O(n^2).
template <typename T, typename Before>
void insertionSort(T* a, int n, Before before) {
    for (int i = 1; i < n; i++) {
        T key = a[i];
        int j = i - 1;
        while (j >= 0 && before(key, a[j])) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

// ---------- Merge sort ----------
// Merge the two sorted halves a[lo..mid] and a[mid+1..hi] using temp. O(hi - lo)
template <typename T, typename Before>
void mergeHalves(T* a, T* temp, int lo, int mid, int hi, Before before) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        // take from the right half only if it is strictly before: keeps the sort stable
        if (before(a[j], a[i])) temp[k++] = a[j++];
        else                    temp[k++] = a[i++];
    }
    while (i <= mid) temp[k++] = a[i++];
    while (j <= hi)  temp[k++] = a[j++];
    for (k = lo; k <= hi; k++) a[k] = temp[k];
}

// Recursion: split in half, sort each half, merge. Depth log n, O(n) work per level.
template <typename T, typename Before>
void mergeSortRec(T* a, T* temp, int lo, int hi, Before before) {
    if (lo >= hi) return;                 // base case: 0 or 1 element is already sorted
    int mid = lo + (hi - lo) / 2;
    mergeSortRec(a, temp, lo, mid, before);
    mergeSortRec(a, temp, mid + 1, hi, before);
    mergeHalves(a, temp, lo, mid, hi, before);
}

template <typename T, typename Before>
void mergeSort(T* a, int n, Before before) {
    if (n < 2) return;
    T* temp = new T[n];                   // one O(n) buffer shared by every merge
    mergeSortRec(a, temp, 0, n - 1, before);
    delete[] temp;
}

// ---------- Binary search on the feed ----------
// feed is sorted newest first (timestamps decreasing).
// Returns the first index whose post is strictly older than t, or n if none is.
// Each step halves the range [lo, hi): O(log n).
inline int firstPostBefore(Post** feed, int n, long long t) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (feed[mid]->timestamp < t) hi = mid;   // mid is older: answer is mid or to its left
        else                          lo = mid + 1;
    }
    return lo;
}

#endif
