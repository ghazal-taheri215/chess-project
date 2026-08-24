#ifndef BOARD_H
#define BOARD_H

#include "Position.h"
#include "Piece.h"
#include <memory>	// For std::unique_ptr and other smart pointers

class Board {
private:
    std::unique_ptr<Piece> squares[8][8];
    Position enPassantTarget;

public:
    Board();
    // Since unique_ptr is used, pieces are automatically freed from memory
    ~Board() = default;

	// Clear the entire board
    void clearBoard();

   
    Piece* getPiece(Position pos) const;
    
   
    void setPiece(Position pos, std::unique_ptr<Piece> piece);
    
 
    std::unique_ptr<Piece> takePiece(Position pos);

    bool movePiece(Position from, Position to);
    bool isEmpty(Position pos) const;
    bool hasEnemyPiece(Position pos, Color myColor) const;
    bool hasFriendlyPiece(Position pos, Color myColor) const;
    bool isPathClear(Position from, Position to) const;			// Check if the path between two squares is clear

    Position findKing(Color color) const;			// Find the king's position for a given color
    bool isSquareUnderAttack(Position pos, Color byColor) const;
    bool isKingInCheck(Color color) const;		// Check if the king of a given color is in check

    void setEnPassantTarget(Position pos);
    Position getEnPassantTarget() const;
};

#endif