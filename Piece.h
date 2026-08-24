//Base class header
#ifndef PIECE_H
#define PIECE_H

#include "Position.h"

class Board;

enum Color {
    WHITE,
    BLACK
};
// Abstract base class for all chess pieces
class Piece {
protected:
    Color color;
    Position position;	// Current position of the piece on the board

public:
   
    Piece(Color color, Position position);
    virtual ~Piece();	// Virtual destructor

    Color getColor() const;
    Position getPosition() const;
    
    // (Pure Virtual) 
    virtual char getSymbol() const = 0;
    
	//A method to change the piece's position on the board
    void setPosition(Position newPosition);

	// Pure virtual function to check if the piece's move is valid
    virtual bool isValidMove(Position to, const Board& board) const = 0;
};

#endif
