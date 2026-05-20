#include "Parser.hpp"
#include <fstream>
#include <sstream>
#include <vector>
#include <iostream>
#include <algorithm>

static std::string stripCommentsAndTrim(const std::string& line) {
    std::string clean = line;
    size_t hashPos = clean.find('#');
    if (hashPos != std::string::npos) {
        clean = clean.substr(0, hashPos);
    }
    // Trim right
    while (!clean.empty() && std::isspace(static_cast<unsigned char>(clean.back()))) {
        clean.pop_back();
    }
    // Trim left
    size_t start = 0;
    while (start < clean.size() && std::isspace(static_cast<unsigned char>(clean[start]))) {
        start++;
    }
    return clean.substr(start);
}

std::optional<Board> Parser::parseFile(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filepath << "\n";
        return std::nullopt;
    }

    std::string line;
    int size = -1;
    std::vector<int> grid;

    while (std::getline(file, line)) {
        std::string clean = stripCommentsAndTrim(line);
        if (clean.empty()) {
            continue; // Skip empty lines or comment-only lines
        }

        std::stringstream ss(clean);
        if (size == -1) {
            // First non-empty line must be the size of the board
            if (!(ss >> size) || (ss >> clean)) {
                std::cerr << "Error: Invalid format for board size on line: \"" << line << "\"\n";
                return std::nullopt;
            }
            if (size < 2) {
                std::cerr << "Error: Puzzle size must be at least 2. Got: " << size << "\n";
                return std::nullopt;
            }
            grid.reserve(size * size);
        } else {
            // Subsequent lines are grid row values
            int val;
            while (ss >> val) {
                grid.push_back(val);
            }
            // Check if there was any parsing failure (e.g. non-integer characters)
            if (!ss.eof() && ss.fail()) {
                std::cerr << "Error: Non-integer value found in line: \"" << line << "\"\n";
                return std::nullopt;
            }
        }
    }

    if (size == -1) {
        std::cerr << "Error: File is empty or does not specify board size.\n";
        return std::nullopt;
    }

    if (grid.size() != static_cast<size_t>(size * size)) {
        std::cerr << "Error: Number of values parsed (" << grid.size() 
                  << ") does not match size of grid (" << size << "x" << size << " = " << size * size << ")\n";
        return std::nullopt;
    }

    Board board(size, grid);
    if (!board.isValid()) {
        std::cerr << "Error: Parsed board is invalid (contains duplicates or numbers out of range [0, " << (size * size - 1) << "]).\n";
        return std::nullopt;
    }

    return board;
}
