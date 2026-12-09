#include "recommend.hpp"
#include <algorithm>
#include <cmath>

Matrix<double> cosineDistances(const Table& ratings) {
    const auto n = ratings.size();
    Matrix<double> distances(n);
    std::vector<double> norms(n);
    for (std::size_t u = 0; u < n; ++u) {
        for (double r : ratings[u]) {
            if (!std::isfinite(r) || (r != 0 && (r < 1 || r > 5)))
                throw std::invalid_argument("Expected ratings from 1 to 5, or 0 for missing");
            norms[u] += r * r;
        }
        norms[u] = std::sqrt(norms[u]);
    }
    for (std::size_t u = 0; u < n; ++u) {
        for (std::size_t v = u + 1; v < n; ++v) {
            double dot = 0;
            for (std::size_t i = 0; i < ratings[u].size(); ++i)
                dot += ratings[u][i] * ratings[v][i];
            const double denominator = norms[u] * norms[v];
            const double similarity = denominator ? std::clamp(dot / denominator, 0.0, 1.0) : 0;
            distances.set(u, v, 1 - similarity);
            distances.set(v, u, 1 - similarity);
        }
    }
    return distances;
}

std::vector<std::vector<Recommendation>> recommend(
    const Table& ratings, const Groups& groups, std::size_t limit) {
    std::vector<std::vector<Recommendation>> result(ratings.size());
    for (const auto& group : groups) {
        std::vector<double> sums(ratings.front().size());
        std::vector<std::size_t> votes(sums.size());
        for (auto user : group) {
            for (std::size_t i = 0; i < sums.size(); ++i) {
                if (ratings[user][i] > 0) {
                    sums[i] += ratings[user][i];
                    ++votes[i];
                }
            }
        }
        for (auto user : group) {
            auto& choices = result[user];
            if (std::none_of(ratings[user].begin(), ratings[user].end(),
                             [](double r) { return r > 0; })) continue;
            for (std::size_t i = 0; i < sums.size(); ++i) {
                if (ratings[user][i] == 0 && votes[i] > 0)
                    choices.push_back({i, sums[i] / votes[i], votes[i]});
            }
            std::sort(choices.begin(), choices.end(), [](const auto& a, const auto& b) {
                if (a.score != b.score) return a.score > b.score;
                if (a.votes != b.votes) return a.votes > b.votes;
                return a.item < b.item;
            });
            if (choices.size() > limit) choices.resize(limit);
        }
    }
    return result;
}
