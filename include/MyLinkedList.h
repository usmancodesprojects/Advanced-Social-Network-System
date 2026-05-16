#pragma once

template <typename T>
class MyLinkedList {
public:
    // Node for the custom singly linked list.
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };

private:
    // Head and tail are both stored so push_back stays O(1).
    Node* head;
    Node* tail;
    int sz;

public:
    MyLinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    // Deep copy keeps graph adjacency lists independent from each other.
    MyLinkedList(const MyLinkedList& other) : head(nullptr), tail(nullptr), sz(0) {
        Node* cur = other.head;
        while (cur) { push_back(cur->data); cur = cur->next; }
    }

    MyLinkedList& operator=(const MyLinkedList& other) {
        if (this == &other) return *this;
        clear();
        Node* cur = other.head;
        while (cur) { push_back(cur->data); cur = cur->next; }
        return *this;
    }

    ~MyLinkedList() { clear(); }

    void push_front(const T& val) {
        Node* n = new Node(val);
        n->next = head;
        head = n;
        if (!tail) tail = head;
        sz++;
    }

    void push_back(const T& val) {
        Node* n = new Node(val);
        if (!tail) { head = tail = n; }
        else { tail->next = n; tail = n; }
        sz++;
    }

    void pop_front() {
        if (!head) return;
        Node* tmp = head;
        head = head->next;
        if (!head) tail = nullptr;
        delete tmp;
        sz--;
    }

    // Used heavily for removing friendships from adjacency lists.
    bool remove(const T& val) {
        Node* prev = nullptr;
        Node* cur = head;
        while (cur) {
            if (cur->data == val) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                if (cur == tail) tail = prev;
                delete cur;
                sz--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    Node* getHead() const { return head; }
    int size() const { return sz; }
    bool empty() const { return sz == 0; }

    void clear() {
        // Release every node to avoid memory leaks.
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
        tail = nullptr;
        sz = 0;
    }

    bool contains(const T& val) const {
        Node* cur = head;
        while (cur) {
            if (cur->data == val) return true;
            cur = cur->next;
        }
        return false;
    }
};
