#include "Utils.h"
#include <cctype>	//  for std::tolower

// Function to convert all characters of a string to lowercase
std::string Utils::toLowerCase(std::string text) {
    for (int i = 0; i < (int)text.size(); i++) {
        text[i] = std::tolower(text[i]);
    }
    return text;
}

Position Utils::chessToPosition(const std::string& input) {
    if (input.size() != 2) {
        return Position(-1, -1);
    }

    std::string text = toLowerCase(input);

    char file = text[0]; // a-h
    char rank = text[1]; // 1-8

    if (file < 'a' || file > 'h') {
        return Position(-1, -1);
    }

    if (rank < '1' || rank > '8') {
        return Position(-1, -1);
    }

    int col = file - 'a';
    int row = 8 - (rank - '0');

    return Position(row, col);
}

std::string Utils::positionToChess(Position pos) {
    if (!pos.isValid()) {
        return "invalid";
    }

    char file = 'a' + pos.col;
    char rank = '8' - pos.row;

    std::string result = "";
    result += file;
    result += rank;

    return result;
}
