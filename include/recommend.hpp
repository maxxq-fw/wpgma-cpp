#pragma once
#include "input.hpp"

using Groups = std::vector<std::vector<std::size_t>>;

struct Recommendation {
    std::size_t item;
    double score;
    std::size_t votes;
};

Matrix<double> cosineDistances(const Table& ratings);
std::vector<std::vector<Recommendation>> recommend(
    const Table& ratings, const Groups& groups, std::size_t limit);
