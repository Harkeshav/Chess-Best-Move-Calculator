#include "State.h"
#include <sstream>
#include <cctype>
#include <cmath>
#include <map>
#include <iostream>
State::State(const std::string& fen) {
    board = std::vector<std::vector<char>>(8, std::vector<char>(8, ' '));
    std::stringstream ss(fen);
    std::string boardPart, turnPart, castlingPart;
    ss >> boardPart >> turnPart >> castlingPart;

    int r = 0, c = 0;
    for (char ch : boardPart) {
        if (ch == '/') { r++; c = 0; }
        else if (std::isdigit(ch)) { c += (ch - '0'); }
        else { board[r][c] = ch; c++; }
    }

    whiteToMove = (turnPart == "w");

    // Parse Castling Rights from FEN
    if (castlingPart != "-") {
        for (char ch : castlingPart) {
            if (ch == 'K') castling.wK = true;
            if (ch == 'Q') castling.wQ = true;
            if (ch == 'k') castling.bK = true;
            if (ch == 'q') castling.bQ = true;
        }
    }
}
void State::printBoard() const {
   std::map<char, std::string> cleanPieces = {
        {'P', "P"}, {'N', "N"}, {'B', "B"}, {'R', "R"}, {'Q', "Q"}, {'K', "K"},
        {'p', "p"}, {'n', "n"}, {'b', "b"}, {'r', "r"}, {'q', "q"}, {'k', "k"},
        {' ', "."} 
    };

    std::cout << "\n  +-----------------+\n";

    for (int r = 0; r < 8; ++r) {
        // Print the row number
        std::cout << (8 - r) << " | ";

        for (int c = 0; c < 8; ++c) {
            char piece = board[r][c];
            // Print the piece with a space next to it so it forms a nice square grid
            std::cout << cleanPieces[piece] << " ";
        }
        std::cout << "|\n";
    }

    std::cout << "  +-----------------+\n";
    std::cout << "    a b c d e f g h\n";
    std::cout << "  Turn: " << (whiteToMove ? "White" : "Black") << "\n\n";
}

void State::makeMove(const Move& move) {
    // 1. Save current castling state to history before changing anything
    castlingHistory.push_back(castling);

    char piece = move.piece;
    board[move.fromRow][move.fromCol] = ' ';
    
    // 2. Detect Castling (King moves exactly 2 squares horizontally)
    bool isCastling = (std::toupper(piece) == 'K' && std::abs(move.toCol - move.fromCol) == 2);
    
    if (isCastling) {
        board[move.toRow][move.toCol] = piece;
        // Move the Rook
        if (move.toCol == 6) { // Kingside
            board[move.toRow][5] = board[move.toRow][7]; 
            board[move.toRow][7] = ' ';
        } else if (move.toCol == 2) { // Queenside
            board[move.toRow][3] = board[move.toRow][0]; 
            board[move.toRow][0] = ' ';
        }
    } 
    // Standard Pawn Promotion
    else if (piece == 'P' && move.toRow == 0) { board[move.toRow][move.toCol] = 'Q'; }
    else if (piece == 'p' && move.toRow == 7) { board[move.toRow][move.toCol] = 'q'; }
    // Normal Move
    else { board[move.toRow][move.toCol] = piece; }

    // 3. Update Castling Rights (Lock out if King or Rook moves, or Rook is captured)
    if (piece == 'K') { castling.wK = false; castling.wQ = false; }
    if (piece == 'k') { castling.bK = false; castling.bQ = false; }
    
    // White Rooks
    if ((move.fromRow == 7 && move.fromCol == 7) || (move.toRow == 7 && move.toCol == 7)) castling.wK = false;
    if ((move.fromRow == 7 && move.fromCol == 0) || (move.toRow == 7 && move.toCol == 0)) castling.wQ = false;
    // Black Rooks
    if ((move.fromRow == 0 && move.fromCol == 7) || (move.toRow == 0 && move.toCol == 7)) castling.bK = false;
    if ((move.fromRow == 0 && move.fromCol == 0) || (move.toRow == 0 && move.toCol == 0)) castling.bQ = false;

    whiteToMove = !whiteToMove;
}
void State::unmakeMove(const Move& move, char capturedPiece) {
    whiteToMove = !whiteToMove;
    char piece = move.piece;

    bool isCastling = (std::toupper(piece) == 'K' && std::abs(move.toCol - move.fromCol) == 2);

    if (isCastling) {
        board[move.fromRow][move.fromCol] = piece;
        board[move.toRow][move.toCol] = ' '; // Clear King destination
        
        // Undo Rook Move
        if (move.toCol == 6) { // Kingside
            board[move.toRow][7] = board[move.toRow][5]; 
            board[move.toRow][5] = ' ';
        } else if (move.toCol == 2) { // Queenside
            board[move.toRow][0] = board[move.toRow][3]; 
            board[move.toRow][3] = ' ';
        }
    } else {
        board[move.fromRow][move.fromCol] = piece;
        board[move.toRow][move.toCol] = capturedPiece;
    }

    // Restore previous castling rights
    if (!castlingHistory.empty()) {
        castling = castlingHistory.back();
        castlingHistory.pop_back();
    }
}
#include "State.h"

// 1. Make sure it has the "State::" prefix AND the "const" at the end!
bool State::inBounds(int r, int c) const {
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

// 2. Double check your empty space character (usually ' ' or '.')
bool State::isEmpty(int r, int c) const {
    return board[r][c] == ' '; 
}

// 3. Make sure the signature matches your header perfectly
bool State::isEnemy(int r, int c) const {
    if (!inBounds(r, c) || isEmpty(r, c)) return false;
    
    char piece = board[r][c];
    // If it's white's turn, an enemy is lowercase (black). If black's turn, uppercase (white).
    if (whiteToMove) {
        return piece >= 'a' && piece <= 'z';
    } else {
        return piece >= 'A' && piece <= 'Z';
    }
}