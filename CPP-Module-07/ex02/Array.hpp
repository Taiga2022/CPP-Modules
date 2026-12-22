#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <stdexcept>

template <typename T>
class Array {
public:
    Array() : data_(0), size_(0) {}
    explicit Array(unsigned int n) : data_(n ? new T[n]() : 0), size_(n) {}
    Array(const Array& other) : data_(0), size_(0) {
        *this = other;
    }
    ~Array() { delete[] data_; }

    Array& operator=(const Array& other) {
        if (this != &other) {
            T* copy = other.size_ ? new T[other.size_]() : 0;
            try {
                for (unsigned int i = 0; i < other.size_; ++i)
                    copy[i] = other.data_[i];
            } catch (...) {
                delete[] copy;
                throw;
            }
            delete[] data_;
            data_ = copy;
            size_ = other.size_;
        }
        return *this;
    }

    T& operator[](unsigned int index) {
        if (index >= size_)
            throw std::out_of_range("Array index out of range");
        return data_[index];
    }
    const T& operator[](unsigned int index) const {
        if (index >= size_)
            throw std::out_of_range("Array index out of range");
        return data_[index];
    }
    unsigned int size() const { return size_; }

private:
    T* data_;
    unsigned int size_;
};

#endif
