#pragma once

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        explicit Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
    };

    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}
    ~DoublyLinkedList() { clear(); }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void pushFront(const T& v) {                  
        Node* n = new Node(v);
        n->next = head_;
        if (head_) head_->prev = n; else tail_ = n;
        head_ = n;
        ++size_;
    }
    void pushBack(const T& v) {                  
        Node* n = new Node(v);
        n->prev = tail_;
        if (tail_) tail_->next = n; else head_ = n;
        tail_ = n;
        ++size_;
    }
    void clear() {
        while (head_) { Node* nx = head_->next; delete head_; head_ = nx; }
        tail_ = nullptr;
        size_ = 0;
    }
    Node* head() const { return head_; }
    Node* tail() const { return tail_; }
    int size() const { return size_; }

private:
    Node* head_;
    Node* tail_;
    int size_;
};
