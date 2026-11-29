#pragma once
#include <vector>
#include <string>
#include "Move.h"
// Add this struct inside your State class, or right above it
struct CastlingRights {
    bool wK, wQ, bK, bQ;
};

class State {
public:
    std::vector<std::vector<char>> board;
    bool whiteToMove;
    
    // Current castling rights
    CastlingRights castling = {false, false, false, false};
    
    // History stack to restore rights during unmakeMove
    std::vector<CastlingRights> castlingHistory;

    State(const std::string& fen = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");

    void makeMove(const Move& move);
    void unmakeMove(const Move& move, char capturedPiece);
    void printBoard() const;
    bool inBounds(int r, int c) const;
    bool isEmpty(int r, int c) const;
    bool isEnemy(int r, int c) const;
};