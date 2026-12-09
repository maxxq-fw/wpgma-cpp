#pragma once
#include "matrix.hpp"
#include <string>

using Table = std::vector<std::vector<double>>;
Table readTable(const std::string& path);
Matrix<double> distanceMatrix(const Table& rows);
