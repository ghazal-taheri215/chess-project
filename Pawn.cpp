#include "Pawn.h"
#include "Board.h"


Pawn::Pawn(Color color, Position position)
    : Piece(color, position) {
}


char Pawn::getSymbol() const {
    return (color == WHITE) ? 'P' : 'p';
}

bool Pawn::isValidMove(Position to, const Board& board) const {
    if (!to.isValid()) {
        return false;
    }

    int direction = (color == WHITE) ? -1 : 1;
    int startRow = (color == WHITE) ? 6 : 1;

    int rowDiff = to.row - position.row;
    int colDiff = to.col - position.col;

	// Simple move one square forward
    if (colDiff == 0 && rowDiff == direction && board.isEmpty(to)) {
        return true;
    }

	// Move two squares forward from the starting row
    if (colDiff == 0 && rowDiff == 2 * direction && position.row == startRow) {
        Position middle(position.row + direction, position.col);
        if (board.isEmpty(middle) && board.isEmpty(to)) {
            return true;
        }
    }
	// Diagonal move to capture
    if ((colDiff == 1 || colDiff == -1) && rowDiff == direction) {
        if (board.hasEnemyPiece(to, color)) {
            return true;
        }
        
        //En Passant
        Position enPassant = board.getEnPassantTarget();
        if (to == enPassant) {
            return true;
        }
    }

    return false;
}
