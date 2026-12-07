#pragma once
#include "matrix.hpp"

struct Merge {
    std::size_t left, right, parent;
    double distance;
};

class Wpgma {
public:
    explicit Wpgma(Matrix<double> distances);
    const Matrix<double>& distances() const noexcept { return distances_; }
    const std::vector<std::size_t>& clusters() const noexcept { return clusters_; }
    Merge mergeClosest();

private:
    Matrix<double> distances_;
    std::vector<std::size_t> clusters_;
    std::size_t nextId_;
};
