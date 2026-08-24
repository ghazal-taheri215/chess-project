#ifndef PAWN_H
#define PAWN_H

#include "Piece.h"

class Pawn : public Piece {
public:
    Pawn(Color color, Position position);
    
   //  returns 'P' for white and 'p' for black
    char getSymbol() const override;
    
    bool isValidMove(Position to, const Board& board) const override;
};

#endif
