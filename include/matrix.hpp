#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

template <typename T>
class Matrix {
public:
    explicit Matrix(std::size_t size) : size_(size) {
        if (size && size > data_.max_size() / size)
            throw std::length_error("Matrix is too large");
        data_.resize(size * size);
    }

    std::size_t size() const noexcept { return size_; }

    T get(std::size_t row, std::size_t col) const {
        return data_.at(index(row, col));
    }

    void set(std::size_t row, std::size_t col, const T& value) {
        data_.at(index(row, col)) = value;
    }

private:
    std::size_t index(std::size_t row, std::size_t col) const {
        if (row >= size_ || col >= size_)
            throw std::out_of_range("Matrix index out of range");
        return row * size_ + col;
    }

    std::size_t size_;
    std::vector<T> data_;
};
