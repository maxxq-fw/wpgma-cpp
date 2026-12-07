#include "wpgma.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>
#include <utility>

Wpgma::Wpgma(Matrix<double> distances)
    : distances_(std::move(distances)), clusters_(distances_.size()), nextId_(clusters_.size()) {
    if (clusters_.empty())
        throw std::invalid_argument("Expected at least one object");
    std::iota(clusters_.begin(), clusters_.end(), std::size_t{0});
    for (std::size_t i = 0; i < clusters_.size(); ++i) {
        if (distances_.get(i, i) != 0)
            throw std::invalid_argument("Diagonal distances must be zero");
        for (std::size_t j = i + 1; j < clusters_.size(); ++j) {
            const double d = distances_.get(i, j);
            if (!std::isfinite(d) || d < 0)
                throw std::invalid_argument("Distances must be finite and non-negative");
            if (d != distances_.get(j, i))
                throw std::invalid_argument("Distance matrix must be symmetric");
        }
    }
}

Merge Wpgma::mergeClosest() {
    const auto n = clusters_.size();
    if (n < 2)
        throw std::logic_error("Only one cluster remains");

    std::size_t left = 0, right = 1;
    double best = distances_.get(left, right);
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t j = i + 1; j < n; ++j) {
            const double d = distances_.get(i, j);
            if (d < best) {
                left = i;
                right = j;
                best = d;
            }
        }
    }

    Matrix<double> reduced(n - 1);
    for (std::size_t i = 0; i < n; ++i) {
        if (i == right) continue;
        for (std::size_t j = i + 1; j < n; ++j) {
            if (j == right) continue;
            double d = distances_.get(i, j);
            if (i == left || j == left) {
                const auto other = (i == left) ? j : i;
                const double second = distances_.get(right, other);
                // Both child clusters have equal weight regardless of size.
                const auto lo = std::min(d, second);
                const auto hi = std::max(d, second);
                d = lo + (hi - lo) / 2.0;
            }
            const auto row = i < right ? i : i - 1;
            const auto col = j < right ? j : j - 1;
            reduced.set(row, col, d);
            reduced.set(col, row, d);
        }
    }
    const Merge merge{clusters_[left], clusters_[right], nextId_++, best};
    clusters_[left] = merge.parent;
    clusters_.erase(clusters_.begin() + right);
    distances_ = std::move(reduced);
    return merge;
}
