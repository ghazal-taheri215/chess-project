#ifndef ROOK_H
#define ROOK_H

#include "Piece.h"

class Rook : public Piece {
private:
    bool hasMoved;	// Has the rook moved before?

public:
    Rook(Color color, Position position);

    // White = 'R', Black = 'r'
    char getSymbol() const override;

    bool isValidMove(Position to, const Board& board) const override;

    bool moved() const;
    void setMoved();
};

#endif
