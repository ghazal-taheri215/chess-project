#include "Rook.h"
#include "Board.h"

Rook::Rook(Color color, Position position)
    : Piece(color, position), hasMoved(false) {
}

char Rook::getSymbol() const {
    return (color == WHITE) ? 'R' : 'r';
}

bool Rook::isValidMove(Position to, const Board& board) const {
    if (!to.isValid() || to == position)
        return false;

    if (board.hasFriendlyPiece(to, color))
        return false;

	// Rook moves only horizontally or vertically
    bool sameRow = (to.row == position.row);
    bool sameCol = (to.col == position.col);

    if (!sameRow && !sameCol)
        return false;

	// The path between source and target must be clear
    return board.isPathClear(position, to);
}

bool Rook::moved() const {
    return hasMoved;
}

void Rook::setMoved() {
    hasMoved = true;
}
