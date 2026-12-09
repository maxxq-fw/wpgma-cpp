#include "input.hpp"
#include <fstream>
#include <sstream>
#include <utility>

Table readTable(const std::string& path) {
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
    return rows;
}

Matrix<double> distanceMatrix(const Table& rows) {
    if (rows.size() != rows.front().size())
        throw std::runtime_error("Expected a square distance matrix");
    Matrix<double> matrix(rows.size());
    for (std::size_t i = 0; i < rows.size(); ++i)
        for (std::size_t j = 0; j < rows.size(); ++j)
            matrix.set(i, j, rows[i][j]);
    return matrix;
}

