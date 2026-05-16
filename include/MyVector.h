#pragma once
#include <stdexcept>
#include <cstring>

template <typename T>
class MyVector {
private:
    // Custom dynamic array used instead of std::vector.
    // It stores elements in a raw array and doubles capacity when full.
    T* data;
    int sz;
    int cap;

    void resize(int newCap) {
        T* newData = new T[newCap];
        for (int i = 0; i < sz; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        cap = newCap;
    }

public:
    MyVector() : data(new T[2]), sz(0), cap(2) {}

    // Deep copy is required because the class manages dynamic memory manually.
    MyVector(const MyVector& other) : data(new T[other.cap]), sz(other.sz), cap(other.cap) {
        for (int i = 0; i < sz; i++)
            data[i] = other.data[i];
    }

    MyVector& operator=(const MyVector& other) {
        if (this == &other) return *this;
        delete[] data;
        cap = other.cap;
        sz = other.sz;
        data = new T[cap];
        for (int i = 0; i < sz; i++)
            data[i] = other.data[i];
        return *this;
    }

    ~MyVector() { delete[] data; }

    // Amortized O(1): resize happens only when current capacity is full.
    void push_back(const T& val) {
        if (sz == cap) resize(cap * 2);
        data[sz++] = val;
    }

    void pop_back() {
        if (sz > 0) sz--;
    }

    void removeAt(int idx) {
        if (idx < 0 || idx >= sz) return;
        for (int i = idx; i < sz - 1; i++)
            data[i] = data[i + 1];
        sz--;
    }

    T& operator[](int i) { return data[i]; }
    const T& operator[](int i) const { return data[i]; }

    T& at(int i) {
        if (i < 0 || i >= sz) throw std::out_of_range("MyVector: index out of range");
        return data[i];
    }

    int size() const { return sz; }
    bool empty() const { return sz == 0; }
    void clear() { sz = 0; }

    bool contains(const T& val) const {
        for (int i = 0; i < sz; i++)
            if (data[i] == val) return true;
        return false;
    }

    // Removal shifts later elements left, so order is preserved.
    void remove(const T& val) {
        int idx = -1;
        for (int i = 0; i < sz; i++) {
            if (data[i] == val) { idx = i; break; }
        }
        removeAt(idx);
    }

    // For iteration
    T* begin() { return data; }
    T* end()   { return data + sz; }
    const T* begin() const { return data; }
    const T* end()   const { return data + sz; }
};
