#ifndef KNIGHT_H
#define KNIGHT_H

#include "Piece.h"

// The knight moves in an L-shape and is the only piece that can jump over other pieces
class Knight : public Piece {
public:
    Knight(Color color, Position position);
    
   	 // White = 'N', Black = 'n'
    char getSymbol() const override;
    
    bool isValidMove(Position to, const Board& board) const override;
};

#endif
