#include "King.h"
#include "Board.h"
#include "Rook.h"
#include <cstdlib>

King::King(Color color, Position position)
    : Piece(color, position), hasMoved(false) {
}

char King::getSymbol() const {
    return (color == WHITE) ? 'K' : 'k';
}

bool King::isValidMove(Position to, const Board& board) const {
    if (!to.isValid() || to == position)
        return false;

    if (board.hasFriendlyPiece(to, color))
        return false;

    int rowDiff = std::abs(to.row - position.row);
    int colDiff = std::abs(to.col - position.col);

    if (rowDiff <= 1 && colDiff <= 1)
        return true;

	// Castling: The king (not yet moved) stays on the same rank and moves two squares left or right
    if (rowDiff == 0 && colDiff == 2 && !hasMoved) {
        if (board.isKingInCheck(color))		// If the king is currently in check, castling is not allowed
            return false;

        int row = position.row;

        if (to.col == 6) {
            if (!board.isEmpty(Position(row, 5)) || !board.isEmpty(Position(row, 6)))
                return false;

            Piece* rookPiece = board.getPiece(Position(row, 7));
            Rook* rook = dynamic_cast<Rook*>(rookPiece);

            if (!rook || rook->getColor() != color || rook->moved())
                return false;

            return true;
        }

        if (to.col == 2) {
            if (!board.isEmpty(Position(row, 1)) ||
                !board.isEmpty(Position(row, 2)) ||
                !board.isEmpty(Position(row, 3)))
                return false;

            Piece* rookPiece = board.getPiece(Position(row, 0));
            Rook* rook = dynamic_cast<Rook*>(rookPiece);

            if (!rook || rook->getColor() != color || rook->moved())
                return false;

            return true;
        }
    }

    return false;
}

bool King::moved() const {
    return hasMoved;
}

void King::setMoved() {
    hasMoved = true;
}
