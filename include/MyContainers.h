#pragma once
#include "MyVector.h"
#include "MyLinkedList.h"

// ---------------------------------------------
//  MyStack<T>  -  LIFO using MyVector
// ---------------------------------------------
template <typename T>
class MyStack {
private:
    MyVector<T> data;
    int maxSize;
public:
    MyStack(int maxSz = 1000) : maxSize(maxSz) {}

    // Used by undo: when capped, the oldest action is dropped first.
    void push(const T& val) {
        if (data.size() >= maxSize) data.removeAt(0); // drop oldest if capped
        data.push_back(val);
    }

    void pop() {
        if (!data.empty()) data.pop_back();
    }

    T& top() { return data[data.size() - 1]; }
    const T& top() const { return data[data.size() - 1]; }

    bool empty() const { return data.empty(); }
    int size() const { return data.size(); }
    void clear() { data.clear(); }
};

// ---------------------------------------------
//  MyQueue<T>  -  FIFO using doubly-tracked linked list
// ---------------------------------------------
template <typename T>
class MyQueue {
private:
    MyLinkedList<T> list;
public:
    // FIFO behavior is used for inbox messages and traversal helpers.
    void enqueue(const T& val) { list.push_back(val); }

    void dequeue() { list.pop_front(); }

    T& front() { return list.getHead()->data; }
    const T& front() const { return list.getHead()->data; }

    bool empty() const { return list.empty(); }
    int size() const { return list.size(); }
    void clear() { list.clear(); }
};

// ---------------------------------------------
//  MyMinHeap<T>  -  Min-heap by key (pair<double,T>)
//  T is the value; comparison on .first (double priority)
// ---------------------------------------------
template <typename T>
class MyMinHeap {
public:
    struct Entry {
        double priority;
        T value;
        Entry() : priority(0) {}
        Entry(double p, const T& v) : priority(p), value(v) {}
        bool operator<(const Entry& o) const { return priority < o.priority; }
        bool operator>(const Entry& o) const { return priority > o.priority; }
    };

private:
    MyVector<Entry> heap;

    // Standard array-based binary heap index calculations.
    int parent(int i) { return (i - 1) / 2; }
    int left(int i)   { return 2 * i + 1; }
    int right(int i)  { return 2 * i + 2; }

    void swap(int a, int b) {
        Entry tmp = heap[a];
        heap[a] = heap[b];
        heap[b] = tmp;
    }

    void siftUp(int i) {
        while (i > 0 && heap[i].priority < heap[parent(i)].priority) {
            swap(i, parent(i));
            i = parent(i);
        }
    }

    void siftDown(int i) {
        int n = heap.size();
        while (true) {
            int smallest = i;
            int l = left(i), r = right(i);
            if (l < n && heap[l].priority < heap[smallest].priority) smallest = l;
            if (r < n && heap[r].priority < heap[smallest].priority) smallest = r;
            if (smallest == i) break;
            swap(i, smallest);
            i = smallest;
        }
    }

public:
    // Inserts a value with priority and restores heap order upward.
    void push(double priority, const T& val) {
        heap.push_back(Entry(priority, val));
        siftUp(heap.size() - 1);
    }

    Entry top() const { return heap[0]; }

    void pop() {
        if (heap.empty()) return;
        heap[0] = heap[heap.size() - 1];
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
    }

    bool empty() const { return heap.empty(); }
    int size() const { return heap.size(); }
    void clear() { heap.clear(); }

    // Decrease key: update priority for value == val (linear scan)
    void decreaseKey(const T& val, double newPriority) {
        for (int i = 0; i < heap.size(); i++) {
            if (heap[i].value == val) {
                if (newPriority < heap[i].priority) {
                    heap[i].priority = newPriority;
                    siftUp(i);
                }
                return;
            }
        }
        push(newPriority, val); // not found; insert fresh
    }
};
