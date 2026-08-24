#ifndef KING_H
#define KING_H

#include "Piece.h"

// The king can move one square in any direction
class King : public Piece {
private:
    bool hasMoved;

public:
    King(Color color, Position position);

    // White = 'K', Black = 'k'
    char getSymbol() const override;

    bool isValidMove(Position to, const Board& board) const override;

    bool moved() const;
    void setMoved();
};

#endif
