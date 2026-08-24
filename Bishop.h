#ifndef BISHOP_H
#define BISHOP_H

#include "Piece.h"

// The bishop moves only along diagonals
class Bishop : public Piece {
public:
    Bishop(Color color, Position position);
    
    // White = 'B', Black = 'b'
    char getSymbol() const override;
    
    bool isValidMove(Position to, const Board& board) const override;
};

#endif
