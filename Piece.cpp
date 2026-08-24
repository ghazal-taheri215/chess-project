#include "Piece.h"


Piece::Piece(Color color, Position position)
    : color(color), position(position) {}

Piece::~Piece() {}

Color Piece::getColor() const {
    return color;
}

Position Piece::getPosition() const {
    return position;
}


void Piece::setPosition(Position newPosition) {
    position = newPosition;	// Updates the piece's position to the new position
}
