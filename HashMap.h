#pragma once
#include <string>
#include <cstdint>
#include "DynamicArray.h"

template <typename V>
class HashMap {
    struct Node {
        std::string key;
        V value;
        Node* next;
        Node(const std::string& k, const V& v, Node* n) : key(k), value(v), next(n) {}
    };
    Node** table_;
    int cap_;
    int size_;

    static int indexFor(const std::string& key, int cap) {
        uint64_t h = 5381;                                  
        for (char c : key) h = h * 33 + (unsigned char)c;
        return (int)(h % (uint64_t)cap);
    }
    void rehash() {
        int newCap = cap_ * 2;
        Node** nt = new Node*[newCap]();
        for (int i = 0; i < cap_; ++i) {
            Node* n = table_[i];
            while (n) {
                Node* nx = n->next;
                int idx = indexFor(n->key, newCap);
                n->next = nt[idx];
                nt[idx] = n;
                n = nx;
            }
        }
        delete[] table_;
        table_ = nt;
        cap_ = newCap;
    }

public:
    HashMap() : table_(new Node*[16]()), cap_(16), size_(0) {}
    ~HashMap() { clear(); delete[] table_; }
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    void put(const std::string& key, const V& value) {
        int idx = indexFor(key, cap_);
        for (Node* n = table_[idx]; n; n = n->next)
            if (n->key == key) { n->value = value; return; }
        table_[idx] = new Node(key, value, table_[idx]);
        ++size_;
        if (size_ > cap_ * 3 / 4) rehash();                  
    }
    V* get(const std::string& key) {
        for (Node* n = table_[indexFor(key, cap_)]; n; n = n->next)
            if (n->key == key) return &n->value;
        return nullptr;
    }
    const V* get(const std::string& key) const {
        for (Node* n = table_[indexFor(key, cap_)]; n; n = n->next)
            if (n->key == key) return &n->value;
        return nullptr;
    }
    bool contains(const std::string& key) const { return get(key) != nullptr; }
    void add(const std::string& key, const V& delta) {      
        V* p = get(key);
        if (p) *p += delta; else put(key, delta);
    }
    bool remove(const std::string& key) {
        int idx = indexFor(key, cap_);
        Node* prev = nullptr;
        for (Node* n = table_[idx]; n; prev = n, n = n->next) {
            if (n->key == key) {
                if (prev) prev->next = n->next; else table_[idx] = n->next;
                delete n;
                --size_;
                return true;
            }
        }
        return false;
    }
    int size() const { return size_; }
    DynamicArray<std::string> keys() const {
        DynamicArray<std::string> out;
        for (int i = 0; i < cap_; ++i)
            for (Node* n = table_[i]; n; n = n->next) out.push(n->key);
        return out;
    }
    void clear() {
        for (int i = 0; i < cap_; ++i) {
            Node* n = table_[i];
            while (n) { Node* nx = n->next; delete n; n = nx; }
            table_[i] = nullptr;
        }
        size_ = 0;
    }
};
