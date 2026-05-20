#include "Board.hpp"
#include <cmath>
#include <algorithm>
#include <iomanip>

// Helper to get snail indices
static std::vector<int> getSnailIndices(int N) {
    int top = 0, bottom = N - 1, left = 0, right = N - 1;
    std::vector<int> indices;
    indices.reserve(N * N);
    
    while (top <= bottom && left <= right) {
        // Go right
        for (int i = left; i <= right; ++i) {
            indices.push_back(top * N + i);
        }
        top++;
        
        // Go down
        for (int i = top; i <= bottom; ++i) {
            indices.push_back(i * N + right);
        }
        right--;
        
        if (top <= bottom) {
            // Go left
            for (int i = right; i >= left; --i) {
                indices.push_back(bottom * N + i);
            }
            bottom--;
        }
        
        if (left <= right) {
            // Go up
            for (int i = bottom; i >= top; --i) {
                indices.push_back(i * N + left);
            }
            left++;
        }
    }
    return indices;
}

Board::Board() : size(0), emptyIndex(-1) {}

Board::Board(int size, const std::vector<int>& grid) : size(size), grid(grid) {
    emptyIndex = -1;
    for (int i = 0; i < size * size; ++i) {
        if (grid[i] == 0) {
            emptyIndex = i;
            break;
        }
    }
}

std::vector<int> Board::getSnailGoal(int size) {
    std::vector<int> indices = getSnailIndices(size);
    std::vector<int> goal(size * size, 0);
    for (int i = 0; i < size * size; ++i) {
        goal[indices[i]] = (i == size * size - 1) ? 0 : i + 1;
    }
    return goal;
}

std::vector<int> Board::getSnailSequence() const {
    std::vector<int> indices = getSnailIndices(size);
    std::vector<int> seq;
    seq.reserve(size * size);
    for (int idx : indices) {
        seq.push_back(grid[idx]);
    }
    return seq;
}

std::pair<int, int> Board::getCoordinates(int index) const {
    return {index / size, index % size};
}

std::pair<int, int> Board::getGoalCoordinates(int value, const Board& goal) const {
    for (int i = 0; i < size * size; ++i) {
        if (goal.grid[i] == value) {
            return {i / size, i % size};
        }
    }
    return {-1, -1};
}

static int countInversions(const std::vector<int>& P) {
    int inversions = 0;
    for (size_t i = 0; i < P.size(); ++i) {
        for (size_t j = i + 1; j < P.size(); ++j) {
            if (P[i] > P[j]) {
                inversions++;
            }
        }
    }
    return inversions;
}

bool Board::isSolvable(const Board& goal) const {
    if (!isValid() || size != goal.size) return false;

    // Get snail sequences
    std::vector<int> startSeq = getSnailSequence();
    std::vector<int> goalSeq = goal.getSnailSequence();

    // Map each value to its index in goalSeq
    std::vector<int> goalPos(size * size);
    for (int i = 0; i < size * size; ++i) {
        goalPos[goalSeq[i]] = i;
    }

    std::vector<int> P(size * size);
    for (int i = 0; i < size * size; ++i) {
        P[i] = goalPos[startSeq[i]];
    }

    int inversions = countInversions(P);

    // Get Manhattan distance of 0 between start and goal
    std::pair<int, int> startZero = getCoordinates(emptyIndex);
    std::pair<int, int> goalZero = goal.getCoordinates(goal.emptyIndex);
    int manhattanDistOfZero = std::abs(startZero.first - goalZero.first) + 
                             std::abs(startZero.second - goalZero.second);

    return (inversions + manhattanDistOfZero) % 2 == 0;
}

bool Board::isValid() const {
    if (size < 2) return false;
    if (grid.size() != static_cast<size_t>(size * size)) return false;
    std::vector<bool> seen(size * size, false);
    for (int val : grid) {
        if (val < 0 || val >= size * size) return false;
        if (seen[val]) return false;
        seen[val] = true;
    }
    return true;
}

std::vector<Board> Board::getNeighbors() const {
    std::vector<Board> neighbors;
    std::pair<int, int> zeroCoords = getCoordinates(emptyIndex);
    int r = zeroCoords.first;
    int c = zeroCoords.second;

    // Up, Down, Left, Right moves
    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};

    for (int i = 0; i < 4; ++i) {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if (nr >= 0 && nr < size && nc >= 0 && nc < size) {
            std::vector<int> newGrid = grid;
            int newZeroIdx = nr * size + nc;
            std::swap(newGrid[emptyIndex], newGrid[newZeroIdx]);
            neighbors.push_back(Board(size, newGrid));
        }
    }
    return neighbors;
}

void Board::print() const {
    // Find the max value to format columns nicely
    int maxVal = size * size - 1;
    int width = std::to_string(maxVal).length();
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            std::cout << std::setw(width) << grid[i * size + j] << " ";
        }
        std::cout << "\n";
    }
}

bool Board::operator==(const Board& other) const {
    return size == other.size && grid == other.grid;
}

bool Board::operator!=(const Board& other) const {
    return !(*this == other);
}
