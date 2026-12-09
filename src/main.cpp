#include "wpgma.hpp"
#include <utility>
#include "recommend.hpp"
#include <algorithm>
#include <charconv>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <optional>
#include <string_view>

std::string label(std::size_t id, std::size_t objects) {
    if (id < objects) return "U" + std::to_string(id + 1);
    return "C" + std::to_string(id - objects + 1);
}

void printMatrix(const Wpgma& model, std::size_t objects) {
    const auto& ids = model.clusters();
    std::cout << std::setw(6) << "";
    for (auto id : ids) std::cout << ' ' << std::setw(12) << label(id, objects);
    std::cout << '\n';
    for (std::size_t i = 0; i < ids.size(); ++i) {
        std::cout << std::setw(6) << label(ids[i], objects);
        for (std::size_t j = 0; j < ids.size(); ++j)
            std::cout << ' ' << std::setw(12) << model.distances().get(i, j);
        std::cout << '\n';
    }
}

std::size_t positiveNumber(std::string_view value) {
    std::size_t n = 0;
    auto end = value.data() + value.size();
    auto parsed = std::from_chars(value.data(), end, n);
    if (parsed.ec != std::errc{} || parsed.ptr != end || n == 0)
        throw std::invalid_argument("Expected a positive integer");
    return n;
}

Groups collectGroups(const std::vector<std::size_t>& membership, std::size_t n) {
    Groups byId(n * 2 - 1), groups;
    for (std::size_t u = 0; u < n; ++u) byId[membership[u]].push_back(u);
    for (auto& members : byId)
        if (!members.empty()) groups.push_back(std::move(members));
    std::sort(groups.begin(), groups.end(), [](const auto& a, const auto& b) {
        return a.front() < b.front();
    });
    return groups;
}

int main(int argc, char* argv[]) {
    try {
        bool useRatings = false;
        std::optional<std::string> path;
        std::optional<std::size_t> requestedK, top;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--ratings" && !path && i + 1 < argc) {
                path = argv[++i];
                useRatings = true;
            } else if ((arg == "--k" || arg == "--top") && i + 1 < argc) {
                auto& target = arg == "--k" ? requestedK : top;
                if (target) throw std::invalid_argument("Duplicate option: " + arg);
                target = positiveNumber(argv[++i]);
            } else if (!path && !arg.empty() && arg.front() != '-') {
                path = arg;
            } else {
                throw std::invalid_argument("Invalid argument: " + arg);
            }
        }
        if (top && !useRatings) throw std::invalid_argument("--top requires --ratings");
        const auto input = readTable(path.value_or("data/matrix.txt"));
        Wpgma model(useRatings ? cosineDistances(input) : distanceMatrix(input));
        const auto n = model.clusters().size();
        const auto k = requestedK.value_or(std::min<std::size_t>(2, n));
        if (k > n) throw std::invalid_argument("K exceeds the number of users");
        std::vector<std::size_t> membership(n);
        std::iota(membership.begin(), membership.end(), std::size_t{0});

        std::cout << "Initial distance matrix\n";
        printMatrix(model, n);
        for (std::size_t step = 1; step < n; ++step) {
            const auto m = model.mergeClosest();
            if (step <= n - k)
                for (auto& id : membership)
                    if (id == m.left || id == m.right) id = m.parent;
            std::cout << "\nStep " << step << ": " << label(m.left, n) << " + "
                      << label(m.right, n) << " -> " << label(m.parent, n)
                      << " (distance = " << m.distance << ")\n";
            printMatrix(model, n);
        }
        std::cout << "\nFinal cluster: " << label(model.clusters().front(), n) << '\n';
        const auto groups = collectGroups(membership, n);
        std::cout << "\nClassification result (k = " << k << ")\n";
        for (std::size_t g = 0; g < groups.size(); ++g) {
            std::cout << "Group " << g + 1 << ":";
            for (auto u : groups[g]) std::cout << " U" << u + 1;
            std::cout << '\n';
        }
        if (useRatings) {
            const auto recommendations = recommend(input, groups, top.value_or(3));
            std::cout << "\nRecommendations\n" << std::fixed << std::setprecision(2);
            for (std::size_t u = 0; u < n; ++u) {
                std::cout << "U" << u + 1 << ":";
                if (recommendations[u].empty()) std::cout << " No recommendations";
                for (const auto& item : recommendations[u])
                    std::cout << " P" << item.item + 1 << " (score=" << item.score
                              << ", votes=" << item.votes << ")";
                std::cout << '\n';
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
