#include <iostream>
#include <string>
#include <optional>
#include "Board.hpp"
#include "Parser.hpp"
#include "Generator.hpp"

void printUsage(const std::string& progName) {
    std::cout << "Usage:\n";
    std::cout << "  " << progName << " <puzzle_file>               Parse and check solvability of a file\n";
    std::cout << "  " << progName << " -g <size> [--unsolvable]    Generate a random solvable or unsolvable puzzle of given size\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string arg1 = argv[1];

    if (arg1 == "-h" || arg1 == "--help") {
        printUsage(argv[0]);
        return 0;
    }

    Board initialBoard;
    int size = 0;

    if (arg1 == "-g" || arg1 == "--generate") {
        if (argc < 3) {
            std::cerr << "Error: Generation size must be specified.\n";
            printUsage(argv[0]);
            return 1;
        }
        try {
            size = std::stoi(argv[2]);
        } catch (...) {
            std::cerr << "Error: Invalid size specified: " << argv[2] << "\n";
            return 1;
        }
        if (size < 2) {
            std::cerr << "Error: Puzzle size must be at least 2.\n";
            return 1;
        }

        bool solvable = true;
        if (argc >= 4) {
            std::string opt = argv[3];
            if (opt == "--unsolvable") {
                solvable = false;
            } else {
                std::cerr << "Error: Unknown option " << opt << "\n";
                printUsage(argv[0]);
                return 1;
            }
        }

        std::cout << "Generating a random " << (solvable ? "solvable" : "unsolvable") 
                  << " puzzle of size " << size << "...\n\n";
        initialBoard = Generator::generateRandom(size, solvable);
    } else {
        // Read from file
        std::optional<Board> parsed = Parser::parseFile(arg1);
        if (!parsed) {
            return 1;
        }
        initialBoard = *parsed;
        size = initialBoard.size;
    }

    // Print initial board
    std::cout << "--- Initial Board (" << size << "x" << size << ") ---\n";
    initialBoard.print();
    std::cout << "\n";

    // Generate and print Goal board
    Board goalBoard(size, Board::getSnailGoal(size));
    std::cout << "--- Snail Goal Board (" << size << "x" << size << ") ---\n";
    goalBoard.print();
    std::cout << "\n";

    // Verify Solvability
    std::cout << "--- Solvability Verification ---\n";
    if (initialBoard.isSolvable(goalBoard)) {
        std::cout << "Status: SOLVABLE\n";
        std::cout << "The generated or parsed board is solvable relative to the snail goal state.\n";
        return 0;
    } else {
        std::cout << "Status: UNSOLVABLE\n";
        std::cout << "Error: The board configuration cannot be solved to reach the snail goal state.\n";
        return 1;
    }
}
