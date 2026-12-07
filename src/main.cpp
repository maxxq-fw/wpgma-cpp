#include "wpgma.hpp"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

Matrix<double> readMatrix(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Cannot open file: " + path);
    std::vector<std::vector<double>> rows;
    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(file, line)) {
        ++lineNumber;
        if (lineNumber == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0)
            line.erase(0, 3);
        std::istringstream input(line);
        std::vector<double> row;
        std::string token;
        while (input >> token) {
            std::istringstream number(token);
            double value;
            if (!(number >> value) || !number.eof())
                throw std::runtime_error("Invalid number on line " + std::to_string(lineNumber));
            row.push_back(value);
        }
        if (row.empty()) continue;
        if (!rows.empty() && row.size() != rows.front().size())
            throw std::runtime_error("Unexpected column count on line " + std::to_string(lineNumber));
        rows.push_back(std::move(row));
    }
    if (file.bad()) throw std::runtime_error("Error reading file: " + path);
    if (rows.empty()) throw std::runtime_error("Input file is empty");
    if (rows.size() != rows.front().size())
        throw std::runtime_error("Expected a square distance matrix");
    Matrix<double> matrix(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i)
        for (std::size_t j = 0; j < rows.size(); ++j)
            matrix.set(i, j, rows[i][j]);
    return matrix;
}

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

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Usage: wpgma [matrix.txt]\n";
        return 1;
    }
    try {
        Wpgma model(readMatrix(argc == 2 ? argv[1] : "data/matrix.txt"));
        const auto objects = model.clusters().size();
        std::cout << "Initial distance matrix\n";
        printMatrix(model, objects);
        for (std::size_t step = 1; step < objects; ++step) {
            const Merge m = model.mergeClosest();
            std::cout << "\nStep " << step << ": " << label(m.left, objects) << " + "
                      << label(m.right, objects) << " -> " << label(m.parent, objects)
                      << " (distance = " << m.distance << ")\n";
            printMatrix(model, objects);
        }
        std::cout << "\nFinal cluster: " << label(model.clusters().front(), objects) << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
