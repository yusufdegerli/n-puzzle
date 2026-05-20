#ifndef BOARD_HPP
#define BOARD_HPP

#include <vector>
#include <iostream>

class Board {
public:
    int size;
    std::vector<int> grid;
    int emptyIndex;

    // Constructors
    Board();
    Board(int size, const std::vector<int>& grid);

    // Helpers
    static std::vector<int> getSnailGoal(int size);
    std::vector<int> getSnailSequence() const;
    std::pair<int, int> getCoordinates(int index) const;
    std::pair<int, int> getGoalCoordinates(int value, const Board& goal) const;

    // Solvability and validation
    bool isSolvable(const Board& goal) const;
    bool isValid() const;

    // Operations
    std::vector<Board> getNeighbors() const;
    void print() const;

    // Comparators
    bool operator==(const Board& other) const;
    bool operator!=(const Board& other) const;
};

#endif
