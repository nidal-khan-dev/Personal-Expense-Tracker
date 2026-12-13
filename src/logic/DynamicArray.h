#pragma once
// Our own resizable array (replaces std::vector).
template <typename T>
class DynamicArray {
    T* data_;
    int size_;
    int cap_;

    void reserve(int newCap) {
        T* nd = new T[newCap];
        for (int i = 0; i < size_; ++i) nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        cap_ = newCap;
    }

public:
    DynamicArray() : data_(new T[4]), size_(0), cap_(4) {}
    DynamicArray(const DynamicArray& o) : data_(new T[o.cap_]), size_(o.size_), cap_(o.cap_) {
        for (int i = 0; i < size_; ++i) data_[i] = o.data_[i];
    }
    DynamicArray& operator=(const DynamicArray& o) {
        if (this != &o) {
            T* nd = new T[o.cap_];
            for (int i = 0; i < o.size_; ++i) nd[i] = o.data_[i];
            delete[] data_;
            data_ = nd; size_ = o.size_; cap_ = o.cap_;
        }
        return *this;
    }
    ~DynamicArray() { delete[] data_; }

    void push(const T& v) {                       // O(1) amortized
        if (size_ == cap_) reserve(cap_ * 2);
        data_[size_++] = v;
    }
    void insertAt(int i, const T& v) {            // O(n)
        if (size_ == cap_) reserve(cap_ * 2);
        for (int k = size_; k > i; --k) data_[k] = data_[k - 1];
        data_[i] = v;
        ++size_;
    }
    void removeAt(int i) {                        // O(n)
        for (int k = i; k < size_ - 1; ++k) data_[k] = data_[k + 1];
        --size_;
    }
    T& operator[](int i) { return data_[i]; }
    const T& operator[](int i) const { return data_[i]; }
    int size() const { return size_; }
    bool empty() const { return size_ == 0; }
    void clear() { size_ = 0; }
};
