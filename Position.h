#ifndef POSITION_H
#define POSITION_H

struct Position {
    int row;
    int col;

    Position(int r = -1, int c = -1) : row(r), col(c) {}

    bool isValid() const {
        return row >= 0 && row < 8 && col >= 0 && col < 8;
    }
	//Comparison of two positions
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
	//Checks if two positions are different
    bool operator!=(const Position& other) const {
        return !(*this == other);
    }
};

#endif
