#ifndef GAME_H
#define GAME_H

#include <string>
#include <vector>
#include <memory>
#include "Board.h"
#include "Position.h"
#include "Piece.h"

// This structure is used to store information about a move"
// So that the move can later be undone or kept in history
struct MoveRecord {
    Position from;
    Position to;
    std::unique_ptr<Piece> capturedPiece;		// If a piece was captured at the destination, it is stored here
    std::unique_ptr<Piece> enPassantCaptured;	// If the move was an en passant capture, the captured piece is stored here
    Position prevEnPassantTarget;
    bool wasPromotion;
    bool wasCastling;
    Position rookFrom;
    Position rookTo;
    Color movingColor;  
    
    MoveRecord() : wasPromotion(false), wasCastling(false), movingColor(WHITE) {}
    
    
    MoveRecord(const MoveRecord&) = delete;
    MoveRecord& operator=(const MoveRecord&) = delete;
    
    
    MoveRecord(MoveRecord&&) = default;
    MoveRecord& operator=(MoveRecord&&) = default;
};
 
 // Handles the entire game logic and flow
class Game {
private:
    Board board;
    bool whiteTurn;
    bool gameOver;
    std::vector<MoveRecord> moveHistory;
    std::vector<std::string> notationHistory;

    bool hasLegalMoves(Color color);
    void promotePawnIfNeeded(Position pos);
    void clearHistory();
    std::string posToChess(Position pos) const;

public:
    Game();
    ~Game() = default;

    void initialize();
    void resetGame();	// Reset to the starting state
    void run();

    bool isWhiteTurn() const;
    bool isGameOver() const;

    bool makeMove(Position from, Position to);
    void undoMove();
    void showHistory() const;
    void saveGame(const std::string& filename) const;
    void loadGame(const std::string& filename);
};

#endif