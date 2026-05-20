#include "Generator.hpp"
#include <random>
#include <numeric>
#include <algorithm>

Board Generator::generateRandom(int size, bool solvable) {
    std::vector<int> grid(size * size);
    std::iota(grid.begin(), grid.end(), 0); // Fills with 0, 1, 2, ..., N^2 - 1

    std::random_device rd;
    std::mt19937 g(rd());
    
    // Shuffle the grid to get a random starting state
    std::shuffle(grid.begin(), grid.end(), g);

    Board board(size, grid);
    Board goal(size, Board::getSnailGoal(size));

    bool currentSolvability = board.isSolvable(goal);
    if (currentSolvability != solvable) {
        // Find the first two non-zero tiles and swap them to flip the solvability
        int firstNonZeroIdx = -1;
        int secondNonZeroIdx = -1;
        for (int i = 0; i < size * size; ++i) {
            if (grid[i] != 0) {
                if (firstNonZeroIdx == -1) {
                    firstNonZeroIdx = i;
                } else {
                    secondNonZeroIdx = i;
                    break;
                }
            }
        }
        if (firstNonZeroIdx != -1 && secondNonZeroIdx != -1) {
            std::swap(grid[firstNonZeroIdx], grid[secondNonZeroIdx]);
            board = Board(size, grid);
        }
    }

    return board;
}
