#include "Queen.h"
#include "Board.h"
#include <cstdlib>

Queen::Queen(Color color, Position position)
    : Piece(color, position) {
}

char Queen::getSymbol() const {
    return (color == WHITE) ? 'Q' : 'q';
}

bool Queen::isValidMove(Position to, const Board& board) const {
    if (!to.isValid() || to == position) {
        return false;
    }

    if (board.hasFriendlyPiece(to, color)) {
        return false;
    }

    int rowDiff = std::abs(to.row - position.row);
    int colDiff = std::abs(to.col - position.col);

    bool straightMove = (to.row == position.row || to.col == position.col);	// Straight move (like a rook)
    bool diagonalMove = (rowDiff == colDiff);				// Diagonal move (like bishop)

    if (!straightMove && !diagonalMove) {
        return false;
    }

    return board.isPathClear(position, to);
}
