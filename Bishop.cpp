#include "Bishop.h"
#include "Board.h"
#include <cstdlib>	// For using std::abs to calculate absolute differences

Bishop::Bishop(Color color, Position position)
    : Piece(color, position) {
}

char Bishop::getSymbol() const {
    return (color == WHITE) ? 'B' : 'b';
}

bool Bishop::isValidMove(Position to, const Board& board) const {
    if (!to.isValid() || to == position) {
        return false;
    }

    if (board.hasFriendlyPiece(to, color)) {
        return false;
    }

    int rowDiff = std::abs(to.row - position.row);
    int colDiff = std::abs(to.col - position.col);

    if (rowDiff != colDiff) {	// The row difference must be equal to the column difference
        return false;
    }

    return board.isPathClear(position, to);
}
