#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "Position.h"

// These functions are independent of the game state and are used for data conversion
class Utils {
public:
    static Position chessToPosition(const std::string& input);
    static std::string positionToChess(Position pos);
    static std::string toLowerCase(std::string text);
};

#endif
