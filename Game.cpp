#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <cctype> 		//for work with char
#include <memory>
#include "Game.h"
#include "Display.h"
#include "Utils.h"
#include "Pawn.h"
#include "Rook.h"
#include "Knight.h"
#include "Bishop.h"
#include "Queen.h"
#include "King.h"

using namespace std;

Game::Game() : whiteTurn(true), gameOver(false) {}

void Game::clearHistory() {
    moveHistory.clear();
    notationHistory.clear();
}

// Convert internal program coordinates to chess notation
string Game::posToChess(Position pos) const {
    char col = 'a' + pos.col;
    char row = '8' - pos.row;
    string s = "";
    s += col;
    s += row;
    return s;
}

void Game::initialize() {
    resetGame();	// Just resets the game"
}

// Completely reset the game to its initial state
void Game::resetGame() {
    board.clearBoard();
    clearHistory();
    whiteTurn = true;
    gameOver = false;
    board.setEnPassantTarget(Position(-1, -1));		// Disable en passant

   // Set up black pieces
    board.setPiece(Position(0, 0), std::make_unique<Rook>(BLACK, Position(0, 0)));
    board.setPiece(Position(0, 1), std::make_unique<Knight>(BLACK, Position(0, 1)));
    board.setPiece(Position(0, 2), std::make_unique<Bishop>(BLACK, Position(0, 2)));
    board.setPiece(Position(0, 3), std::make_unique<Queen>(BLACK, Position(0, 3)));
    board.setPiece(Position(0, 4), std::make_unique<King>(BLACK, Position(0, 4)));
    board.setPiece(Position(0, 5), std::make_unique<Bishop>(BLACK, Position(0, 5)));
    board.setPiece(Position(0, 6), std::make_unique<Knight>(BLACK, Position(0, 6)));
    board.setPiece(Position(0, 7), std::make_unique<Rook>(BLACK, Position(0, 7)));

	// Black pawns
    for (int col = 0; col < 8; col++) {
        board.setPiece(Position(1, col), std::make_unique<Pawn>(BLACK, Position(1, col)));
    }

   // Set up white pieces
    board.setPiece(Position(7, 0), std::make_unique<Rook>(WHITE, Position(7, 0)));
    board.setPiece(Position(7, 1), std::make_unique<Knight>(WHITE, Position(7, 1)));
    board.setPiece(Position(7, 2), std::make_unique<Bishop>(WHITE, Position(7, 2)));
    board.setPiece(Position(7, 3), std::make_unique<Queen>(WHITE, Position(7, 3)));
    board.setPiece(Position(7, 4), std::make_unique<King>(WHITE, Position(7, 4)));
    board.setPiece(Position(7, 5), std::make_unique<Bishop>(WHITE, Position(7, 5)));
    board.setPiece(Position(7, 6), std::make_unique<Knight>(WHITE, Position(7, 6)));
    board.setPiece(Position(7, 7), std::make_unique<Rook>(WHITE, Position(7, 7)));

	// white pawns
    for (int col = 0; col < 8; col++) {
        board.setPiece(Position(6, col), std::make_unique<Pawn>(WHITE, Position(6, col)));
    }
}

bool Game::isWhiteTurn() const {
    return whiteTurn;
}

bool Game::isGameOver() const {
    return gameOver;
}

bool Game::hasLegalMoves(Color color) {
    
    for (int r1 = 0; r1 < 8; r1++) {
        for (int c1 = 0; c1 < 8; c1++) {
            Position from(r1, c1);
            Piece* piece = board.getPiece(from);

            if (!piece || piece->getColor() != color)
                continue;

        
            for (int r2 = 0; r2 < 8; r2++) {
                for (int c2 = 0; c2 < 8; c2++) {
                    Position to(r2, c2);

                    if (!piece->isValidMove(to, board))
                        continue;

                   // Simulate a move
                    std::unique_ptr<Piece> captured = board.takePiece(to);
                    std::unique_ptr<Piece> moved = board.takePiece(from);
                    
                    board.setPiece(to, std::move(moved));
                    
                    bool inCheck = board.isKingInCheck(color);
                    
                   // Restore
                    std::unique_ptr<Piece> movedBack = board.takePiece(to);
                    board.setPiece(from, std::move(movedBack));
                    board.setPiece(to, std::move(captured));

                    if (!inCheck)
                        return true;
                }
            }
        }
    }
    return false;
}

void Game::promotePawnIfNeeded(Position pos) {
    Piece* piece = board.getPiece(pos);
    if (!piece)
        return;

    Pawn* pawn = dynamic_cast<Pawn*>(piece);
    if (!pawn)
        return;

    Color color = pawn->getColor();

    if ((color == WHITE && pos.row == 0) ||
        (color == BLACK && pos.row == 7)) {

        char choice;
        while (true) {
            cout << "Pawn promotion! Choose (Q,R,B,N): ";
            cin >> choice;
            choice = toupper(choice);

            if (choice == 'Q' || choice == 'R' || choice == 'B' || choice == 'N')
                break;
            
            cout << "Invalid choice! Please enter Q, R, B, or N.\n";
        }

        // Create a new piece after promotion
        std::unique_ptr<Piece> newPiece;
        
        if (choice == 'Q') 
            newPiece = std::make_unique<Queen>(color, pos);
        else if (choice == 'R') 
            newPiece = std::make_unique<Rook>(color, pos);
        else if (choice == 'B') 
            newPiece = std::make_unique<Bishop>(color, pos);
        else 
            newPiece = std::make_unique<Knight>(color, pos);
        
        board.setPiece(pos, std::move(newPiece));
        cout << "Pawn promoted to " << choice << "!\n";
    }
}

bool Game::makeMove(Position from, Position to) {
    if (gameOver) {
        cout << "Game is already over!\n";
        return false;
    }

    Piece* piece = board.getPiece(from);

    if (!piece) {
        cout << "No piece at this position!\n";
        return false;
    }

    if ((whiteTurn && piece->getColor() != WHITE) ||
        (!whiteTurn && piece->getColor() != BLACK)) {
        cout << "It's not your turn!\n";
        return false;
    }

    if (!piece->isValidMove(to, board)) {
        cout << "Invalid move!\n";
        return false;
    }

    Color movingColor = piece->getColor();
    
    
    MoveRecord record;
    record.from = from;
    record.to = to;
    record.movingColor = movingColor;
    record.prevEnPassantTarget = board.getEnPassantTarget();
    record.wasPromotion = false;
    record.wasCastling = false;
    record.rookFrom = Position(-1, -1);
    record.rookTo = Position(-1, -1);

    Pawn* pawn = dynamic_cast<Pawn*>(piece);
    King* king = dynamic_cast<King*>(piece);
    Rook* rook = dynamic_cast<Rook*>(piece);

    Position enPassant = board.getEnPassantTarget();
    
   
    record.capturedPiece = board.takePiece(to);

   
    if (pawn && to == enPassant && board.isEmpty(to)) {
        int direction = (pawn->getColor() == WHITE) ? 1 : -1;
        Position capturedPawnPos(to.row + direction, to.col);
        record.enPassantCaptured = board.takePiece(capturedPawnPos);
    }

   
    bool castlingMove = false;
    Position rookFrom(-1, -1), rookTo(-1, -1);

    if (king && from.row == to.row && abs(to.col - from.col) == 2) {
        castlingMove = true;

        if (to.col == 6) { 	// Short castling
            rookFrom = Position(from.row, 7);
            rookTo = Position(from.row, 5);
        } else if (to.col == 2) { 	// Long castling
            rookFrom = Position(from.row, 0);
            rookTo = Position(from.row, 3);
        } else {
            cout << "Invalid castling move!\n";
            return false;
        }

        Piece* rookPiece = board.getPiece(rookFrom);
        if (!rookPiece) {
            cout << "Castling rook not found!\n";
            return false;
        }

       // Check that the king does not pass through attacked squares
        Position middle(from.row, (from.col + to.col) / 2);
        
        // Temporarily move the king
        std::unique_ptr<Piece> kingPiece = board.takePiece(from);
        board.setPiece(middle, std::move(kingPiece));
        
        bool middleCheck = board.isKingInCheck(movingColor);
        
        // Return the king to its original position
        std::unique_ptr<Piece> kingBack = board.takePiece(middle);
        board.setPiece(from, std::move(kingBack));

        if (middleCheck) {
            cout << "Illegal castling! King passes through check.\n";
            return false;
        }
    }

    // Move the main piece
    std::unique_ptr<Piece> movedPiece = board.takePiece(from);
    board.setPiece(to, std::move(movedPiece));

    
    if (castlingMove) {
        std::unique_ptr<Piece> rookPiece = board.takePiece(rookFrom);
        board.setPiece(rookTo, std::move(rookPiece));
        
        record.wasCastling = true;
        record.rookFrom = rookFrom;
        record.rookTo = rookTo;
    }


    if (board.isKingInCheck(movingColor)) {
        
        std::unique_ptr<Piece> pieceBack = board.takePiece(to);
        board.setPiece(from, std::move(pieceBack));
        
        if (record.capturedPiece) {
            board.setPiece(to, std::move(record.capturedPiece));
        } else {
            board.setPiece(to, nullptr);
        }

        if (castlingMove) {
            std::unique_ptr<Piece> rookBack = board.takePiece(rookTo);
            board.setPiece(rookFrom, std::move(rookBack));
        }

        if (record.enPassantCaptured) {
            int direction = (movingColor == WHITE) ? 1 : -1;
            Position capPos(to.row + direction, to.col);
            board.setPiece(capPos, std::move(record.enPassantCaptured));
        }

        cout << "Illegal move! Your king is in check.\n";
        return false;
    }

    // Update the king and rook move status
    if (king) {
        king->setMoved();
    }
    
    if (rook) {
        rook->setMoved();
    }
    
    if (castlingMove) {
        Piece* movedRook = board.getPiece(rookTo);
        Rook* movedRookPtr = dynamic_cast<Rook*>(movedRook);
        if (movedRookPtr) {
            movedRookPtr->setMoved();
        }
    }

   
    promotePawnIfNeeded(to);

    
    Piece* finalPiece = board.getPiece(to);
    if (pawn && finalPiece && dynamic_cast<Pawn*>(finalPiece) == nullptr) {
        record.wasPromotion = true;
    }

   
    moveHistory.insert(moveHistory.end(), std::move(record));
    notationHistory.insert(notationHistory.end(), posToChess(from) + posToChess(to));

    
    if (pawn && abs(to.row - from.row) == 2) {
        int middle = (from.row + to.row) / 2;
        board.setEnPassantTarget(Position(middle, from.col));
    } else {
        board.setEnPassantTarget(Position(-1, -1));
    }

   
    whiteTurn = !whiteTurn;
    Color next = whiteTurn ? WHITE : BLACK;

   // Check for game over: checkmate or stalemate
       if (!hasLegalMoves(next)) {
        gameOver = true;
        Display::showBoard(board);

        if (board.isKingInCheck(next)) {
            cout << "CHECKMATE! " << (whiteTurn ? "Black" : "White") << " wins!\n";
        } else {
            cout << "STALEMATE! Draw.\n";
        }
    } else if (board.isKingInCheck(next)) {
        cout << "CHECK!\n";
    }

    return true;
}

void Game::undoMove() {
    if (moveHistory.empty()) {
        cout << "No moves to undo!\n";
        return;
    }

    
    size_t lastIdx = moveHistory.size() - 1;
    MoveRecord lastMove = std::move(moveHistory[lastIdx]);
    
    moveHistory.erase(moveHistory.begin() + lastIdx);
    notationHistory.erase(notationHistory.begin() + (notationHistory.size() - 1));

   
    std::unique_ptr<Piece> piece = board.takePiece(lastMove.to);
    board.setPiece(lastMove.from, std::move(piece));

    
    if (lastMove.capturedPiece) {
        board.setPiece(lastMove.to, std::move(lastMove.capturedPiece));
    } else {
        board.setPiece(lastMove.to, nullptr);
    }

    
    if (lastMove.enPassantCaptured) {
        int direction = (lastMove.movingColor == WHITE) ? 1 : -1;
        Position capPos(lastMove.to.row + direction, lastMove.to.col);
        board.setPiece(capPos, std::move(lastMove.enPassantCaptured));
    }

   
    if (lastMove.wasCastling) {
        std::unique_ptr<Piece> rookPiece = board.takePiece(lastMove.rookTo);
        board.setPiece(lastMove.rookFrom, std::move(rookPiece));
    }

    
    board.setEnPassantTarget(lastMove.prevEnPassantTarget);

    // Switch turn
    whiteTurn = !whiteTurn;

    
    gameOver = false;

    cout << "Undo successful!\n";
}

// Display move history
void Game::showHistory() const {
    cout << "\n=== Move History ===\n";
    if (notationHistory.empty()) {
        cout << "No moves played yet.\n";
    } else {
        for (size_t i = 0; i < notationHistory.size(); i++) {
            cout << (i + 1) << ". " << notationHistory[i] << "   ";
            if ((i + 1) % 4 == 0)
                cout << "\n";
        }
        cout << "\n";
    }
    cout << "====================\n\n";
}

// Save game to file
void Game::saveGame(const string& filename) const {
    ofstream outFile(filename.c_str());
    if (!outFile) {
        cout << "Error opening file for saving!\n";
        return;
    }

   
    outFile << (whiteTurn ? 1 : 0) << "\n";
    outFile << (gameOver ? 1 : 0) << "\n";
    outFile << board.getEnPassantTarget().row << " " << board.getEnPassantTarget().col << "\n";

    
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece* pc = board.getPiece(Position(r, c));
            if (pc == nullptr) {
                outFile << ". ";
            } else {
                outFile << pc->getSymbol();

            
                King* king = dynamic_cast<King*>(pc);
                Rook* rook = dynamic_cast<Rook*>(pc);

                if (king) {
                    outFile << " " << (king->moved() ? 1 : 0) << " ";
                } else if (rook) {
                    outFile << " " << (rook->moved() ? 1 : 0) << " ";
                } else {
                    outFile << " -1 ";
                }
            }
        }
        outFile << "\n";
    }

    outFile.close();
    cout << "Game successfully saved to " << filename << "!\n";
}
// Load game from file
void Game::loadGame(const string& filename) {
    ifstream inFile(filename.c_str());
    if (!inFile) {
        cout << "Error opening file or save file does not exist!\n";
        return;
    }

    board.clearBoard();
    clearHistory();

   
    int wt, go;
    inFile >> wt >> go;
    whiteTurn = (wt == 1);
    gameOver = (go == 1);

    int epRow, epCol;
    inFile >> epRow >> epCol;
    board.setEnPassantTarget(Position(epRow, epCol));

    
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            char sym;
            inFile >> sym;

            Position pos(r, c);

            if (sym == '.') {
                board.setPiece(pos, nullptr);
            } else {
                int movedFlag;
                inFile >> movedFlag;

                Color col = isupper(sym) ? WHITE : BLACK;
                char lowerSym = tolower(sym);
                std::unique_ptr<Piece> pc = nullptr;

                if (lowerSym == 'p') {
                    pc = std::make_unique<Pawn>(col, pos);
                } else if (lowerSym == 'r') {
                    auto rook = std::make_unique<Rook>(col, pos);
                    if (movedFlag == 1) rook->setMoved();
                    pc = std::move(rook);
                } else if (lowerSym == 'n') {
                    pc = std::make_unique<Knight>(col, pos);
                } else if (lowerSym == 'b') {
                    pc = std::make_unique<Bishop>(col, pos);
                } else if (lowerSym == 'q') {
                    pc = std::make_unique<Queen>(col, pos);
                } else if (lowerSym == 'k') {
                    auto king = std::make_unique<King>(col, pos);
                    if (movedFlag == 1) king->setMoved();
                    pc = std::move(king);
                }

                board.setPiece(pos, std::move(pc));
            }
        }
    }

    inFile.close();
    cout << "Game successfully loaded from " << filename << "!\n";
}

// Main game loop
void Game::run() {
    string fromText, toText;

    while (!gameOver) {
        Display::showBoard(board);

        cout << (whiteTurn ? "White" : "Black")
             << " turn\n[Commands: <from> <to> | undo | history | save | load | exit]\n"
             << "Enter move or command: ";

        cin >> fromText;

        if (fromText == "exit") {
            cout << "Exiting game...\n";
            break;
        }
        else if (fromText == "undo") {
            undoMove();
            continue;
        }
        else if (fromText == "history") {
            showHistory();
            continue;
        }
        else if (fromText == "save") {
            saveGame("savegame.txt");
            continue;
        }
        else if (fromText == "load") {
            loadGame("savegame.txt");
            continue;
        }

        cin >> toText;

        Position from = Utils::chessToPosition(fromText);
        Position to = Utils::chessToPosition(toText);

        if (!from.isValid() || !to.isValid()) {
            cout << "Invalid format or command! Use 'e2 e4' format.\n";
            continue;
        }

        makeMove(from, to);
    }

    if (gameOver) {
        cout << "Game over!\n";
    }
}
