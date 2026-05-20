#ifndef PARSER_HPP
#define PARSER_HPP

#include "Board.hpp"
#include <string>
#include <optional>

class Parser {
public:
    static std::optional<Board> parseFile(const std::string& filepath);
};

#endif
