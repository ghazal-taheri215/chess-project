#include <iostream>
#include "Display.h"

using namespace std;

// Function to print the chessboard to the console
void Display::showBoard(const Board& board) {
    cout << "  a b c d e f g h" << endl;

    for (int row = 0; row < 8; row++) {
        cout << 8 - row << " ";

        for (int col = 0; col < 8; col++) {
            Position pos(row, col);
            Piece* piece = board.getPiece(pos);

            if (piece != nullptr) {
                cout << piece->getSymbol() << " ";
            } else {
                cout << ". ";
            }
        }
			
		// Print row numbers again on the right for better readability
        cout << 8 - row << endl;
    }

    cout << "  a b c d e f g h" << endl;
}
