#ifndef QUEEN_H
#define QUEEN_H

#include "Piece.h"

// The queen combines the movement powers of the rook (horizontal/vertical) and the bishop (diagonal)
class Queen : public Piece {
public:
    Queen(Color color, Position position);
    
     // White = 'Q', Black = 'q'
    char getSymbol() const override;
    
    bool isValidMove(Position to, const Board& board) const override;
};

#endif
