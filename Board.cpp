#include "Board.h"
#include "Pawn.h"
#include "King.h"
#include "Rook.h"
#include <memory>
#include <cstdlib> 		//for std::abs

Board::Board() {
    enPassantTarget = Position(-1, -1);
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            squares[row][col] = nullptr;
        }
    }
}

void Board::clearBoard() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            squares[row][col] = nullptr;  
        }
    }
}

Piece* Board::getPiece(Position pos) const {
    if (!pos.isValid()) return nullptr;
    return squares[pos.row][pos.col].get();
}

void Board::setPiece(Position pos, std::unique_ptr<Piece> piece) {
    if (!pos.isValid()) return;
    squares[pos.row][pos.col] = std::move(piece);
    if (squares[pos.row][pos.col] != nullptr) {
        squares[pos.row][pos.col]->setPosition(pos);	// Update piece position
    }
}

std::unique_ptr<Piece> Board::takePiece(Position pos) {
    if (!pos.isValid()) return nullptr;
    return std::move(squares[pos.row][pos.col]);
}

// Simple movement of the piece without checking move rules
bool Board::movePiece(Position from, Position to) {
    if (!from.isValid() || !to.isValid()) return false;
    if (squares[from.row][from.col] == nullptr) return false;

  
    squares[to.row][to.col] = std::move(squares[from.row][from.col]);
    squares[from.row][from.col] = nullptr;

    if (squares[to.row][to.col] != nullptr) {
        squares[to.row][to.col]->setPosition(to);
    }

    return true;
}

bool Board::isEmpty(Position pos) const {
    return getPiece(pos) == nullptr;
}

bool Board::hasEnemyPiece(Position pos, Color myColor) const {
    Piece* piece = getPiece(pos);
    return piece != nullptr && piece->getColor() != myColor;
}

bool Board::hasFriendlyPiece(Position pos, Color myColor) const {
    Piece* piece = getPiece(pos);
    return piece != nullptr && piece->getColor() == myColor;
}

bool Board::isPathClear(Position from, Position to) const {
    if (!from.isValid() || !to.isValid()) return false;

    int rowDiff = to.row - from.row;
    int colDiff = to.col - from.col;

    int rowStep = (rowDiff > 0) ? 1 : (rowDiff < 0) ? -1 : 0;
    int colStep = (colDiff > 0) ? 1 : (colDiff < 0) ? -1 : 0;

    Position current = from;

    while (true) {
        current.row += rowStep;
        current.col += colStep;

        if (current.row == to.row && current.col == to.col) break;
        if (!current.isValid()) return false;	// Off the board
        if (!isEmpty(current)) return false;	// Path is blocked
    }

    return true;
}

Position Board::findKing(Color color) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = getPiece(Position(row, col));
            if (piece != nullptr && piece->getColor() == color) {
                King* king = dynamic_cast<King*>(piece);	// Check if this piece is a king
                if (king != nullptr) {
                    return Position(row, col);	// King found
                }
            }
        }
    }
    return Position(-1, -1);	// King not found (should never happen)
}

bool Board::isSquareUnderAttack(Position pos, Color byColor) const {
    if (!pos.isValid()) return false;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Piece* piece = getPiece(Position(row, col));
            if (piece == nullptr || piece->getColor() != byColor) continue;

            Position piecePos(row, col);

          
            Pawn* pawn = dynamic_cast<Pawn*>(piece);	// Pawn attack check
            if (pawn != nullptr) {
                int direction = (byColor == WHITE) ? -1 : 1;
                Position left(piecePos.row + direction, piecePos.col - 1);
                Position right(piecePos.row + direction, piecePos.col + 1);
                if ((left.isValid() && left == pos) ||
                    (right.isValid() && right == pos)) {
                    return true;
                }
                continue;
            }

           
            King* king = dynamic_cast<King*>(piece);
            if (king != nullptr) {
                int rowDiff = std::abs(piecePos.row - pos.row);
                int colDiff = std::abs(piecePos.col - pos.col);
                if (rowDiff <= 1 && colDiff <= 1) {
                    return true;
                }
                continue;
            }

           
            if (piece->isValidMove(pos, *this)) {
                return true;
            }
        }
    }

    return false;
}

bool Board::isKingInCheck(Color color) const {
    Position kingPos = findKing(color);
    if (!kingPos.isValid()) return false;

    Color enemyColor = (color == WHITE) ? BLACK : WHITE;
    return isSquareUnderAttack(kingPos, enemyColor);
}

void Board::setEnPassantTarget(Position pos) {
    enPassantTarget = pos;
}

Position Board::getEnPassantTarget() const {
    return enPassantTarget;
}