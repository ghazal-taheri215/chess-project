#include "Knight.h"
#include "Board.h"
#include <cstdlib>	// For using std::abs to calculate absolute differences

Knight::Knight(Color color, Position position)
    : Piece(color, position) {
}

char Knight::getSymbol() const {
    return (color == WHITE) ? 'N' : 'n';
}

bool Knight::isValidMove(Position to, const Board& board) const {
    if (!to.isValid() || to == position) {
        return false;
    }

    if (board.hasFriendlyPiece(to, color)) {
        return false;
    }

    int rowDiff = std::abs(to.row - position.row);
    int colDiff = std::abs(to.col - position.col);

	 //No need to check isPathClear() because the knight jumps over pieces
    return (rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2);
}
