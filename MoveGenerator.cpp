#include "MoveGenerator.h"
#include "State.h"
#include <cctype>

// Internal OOP Factory to bundle static piece movement attributes cleanly without vtables
class pieceMovement {
public:
    static const MovementDescriptor& getRookMovement() {
        static MovementDescriptor rook(true, {{1, 0}, {-1, 0}, {0, 1}, {0, -1}});
        return rook;
    }
    static const MovementDescriptor& getBishopMovement() {
        static MovementDescriptor bishop(true, {{1, 1}, {1, -1}, {-1, 1}, {-1, -1}});
        return bishop;
    }
    static const MovementDescriptor& getQueenMovement() {
        static MovementDescriptor queen(true, {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}});
        return queen;
    }
    static const MovementDescriptor& getKnightMovement() {
        static MovementDescriptor knight(false, {{-2, -1}, {-2, 1}, {-1, -2}, {-1, 2}, {1, -2}, {1, 2}, {2, -1}, {2, 1}});
        return knight;
    }
    static const MovementDescriptor& getKingMovement() {
        static MovementDescriptor king(false, {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}});
        return king;
    }
};

std::vector<Move> MoveGenerator::generateLegalMoves(State& state) {
    std::vector<Move> pseudoMoves;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (state.isEmpty(r, c)) continue;

            char piece = state.board[r][c];
            // Ensure proper turn enforcement (White is UPPERCASE, Black is lowercase)
            if (state.whiteToMove && !std::isupper(piece)) continue;
            if (!state.whiteToMove && !std::islower(piece)) continue;

            getPseudoMovesForSquare(state, r, c, pseudoMoves);
        }
    }
    return filterLegalMoves(state, pseudoMoves);
}

void MoveGenerator::getPseudoMovesForSquare(State& state, int r, int c, std::vector<Move>& moves) {
    char type = std::toupper(state.board[r][c]);

    switch (type) {
        case 'R': generateSlidingMoves(state, r, c, pieceMovement::getRookMovement(), moves); break;
        case 'B': generateSlidingMoves(state, r, c, pieceMovement::getBishopMovement(), moves); break;
        case 'Q': generateSlidingMoves(state, r, c, pieceMovement::getQueenMovement(), moves); break;
        case 'N': generateSteppingMoves(state, r, c, pieceMovement::getKnightMovement(), moves); break;
        case 'K': generateSteppingMoves(state, r, c, pieceMovement::getKingMovement(), moves); break;
        case 'P': generatePawnMoves(state, r, c, moves); break;
    }
}

void MoveGenerator::generateSlidingMoves(State& state, int r, int c, const MovementDescriptor& desc, std::vector<Move>& moves) {
    for (const auto& dir : desc.getDirections()) {
        int nextR = r + dir.rowOffset;
        int nextC = c + dir.colOffset;

        while (state.inBounds(nextR, nextC)) {
            if (state.isEmpty(nextR, nextC)) {
                moves.push_back({r, c, nextR, nextC, state.board[r][c]});
            } else {
                if (state.isEnemy(nextR, nextC)) {
                    moves.push_back({r, c, nextR, nextC, state.board[r][c]}); //Capturing
                }
                break; // Straight line path blocked by a piece
            }
            nextR += dir.rowOffset;
            nextC += dir.colOffset;
        }
    }
}

void MoveGenerator::generateSteppingMoves(State& state, int r, int c, const MovementDescriptor& desc, std::vector<Move>& moves) {
    for (const auto& dir : desc.getDirections()) {
        int nextR = r + dir.rowOffset;
        int nextC = c + dir.colOffset;

        if (state.inBounds(nextR, nextC)) {
            if (state.isEmpty(nextR, nextC) || state.isEnemy(nextR, nextC)) {
                moves.push_back({r, c, nextR, nextC, state.board[r][c]});
            }
        }
    }
}

void MoveGenerator::generatePawnMoves(State& state, int r, int c, std::vector<Move>& moves) {
    int direction = state.whiteToMove ? -1 : 1;
    int startRank = state.whiteToMove ? 6 : 1;

    // 1 Square Forward
    int nextR = r + direction;
    if (state.inBounds(nextR, c) && state.isEmpty(nextR, c)) {
        moves.push_back({r, c, nextR, c, state.board[r][c]});
        
        // 2 Squares Forward
        int doubleNextR = r + (2 * direction);
        if (r == startRank && state.isEmpty(doubleNextR, c)) {
            moves.push_back({r, c, doubleNextR, c, state.board[r][c]});
        }
    }

    // Diagonal Captures
    for (int colOffset : {-1, 1}) {
        int nextC = c + colOffset;
        if (state.inBounds(nextR, nextC) && state.isEnemy(nextR, nextC)) {
            moves.push_back({r, c, nextR, nextC, state.board[r][c]});
        }
    }
}

// Assuming this is called inside your main generateLegalMoves loop when evaluating the King
void MoveGenerator::addCastlingMoves(State& state, int r, int c, std::vector<Move>& moves) {
    bool isWhite = state.whiteToMove;
    
    // Validate King is on standard starting square (protects against weird FENs)
    if (isWhite && (r != 7 || c != 4)) return;
    if (!isWhite && (r != 0 || c != 4)) return;

    // You cannot castle out of check
    if (isSquareAttacked(state, r, c, !isWhite)) return;

    if (isWhite) {
        // White Kingside (O-O)
        if (state.castling.wK && state.board[7][7] == 'R') {
            if (state.isEmpty(7, 5) && state.isEmpty(7, 6)) {
                // Transit square and destination square cannot be under attack
                if (!isSquareAttacked(state, 7, 5, false) && !isSquareAttacked(state, 7, 6, false)) {
                    moves.push_back({7, 4, 7, 6, 'K'});
                }
            }
        }
        // White Queenside (O-O-O)
        if (state.castling.wQ && state.board[7][0] == 'R') {
            if (state.isEmpty(7, 1) && state.isEmpty(7, 2) && state.isEmpty(7, 3)) {
                // b1 (7,1) can be attacked, but transit c1 (7,2) and d1 (7,3) cannot
                if (!isSquareAttacked(state, 7, 3, false) && !isSquareAttacked(state, 7, 2, false)) {
                    moves.push_back({7, 4, 7, 2, 'K'});
                }
            }
        }
    } else {
        // Black Kingside (o-o)
        if (state.castling.bK && state.board[0][7] == 'r') {
            if (state.isEmpty(0, 5) && state.isEmpty(0, 6)) {
                if (!isSquareAttacked(state, 0, 5, true) && !isSquareAttacked(state, 0, 6, true)) {
                    moves.push_back({0, 4, 0, 6, 'k'});
                }
            }
        }
        // Black Queenside (o-o-o)
        if (state.castling.bQ && state.board[0][0] == 'r') {
            if (state.isEmpty(0, 1) && state.isEmpty(0, 2) && state.isEmpty(0, 3)) {
                if (!isSquareAttacked(state, 0, 3, true) && !isSquareAttacked(state, 0, 2, true)) {
                    moves.push_back({0, 4, 0, 2, 'k'});
                }
            }
        }
    } 
}          
std::vector<Move> MoveGenerator::filterLegalMoves(State& state, const std::vector<Move>& pseudoMoves) {
    std::vector<Move> legalMoves;
    for (const auto& move : pseudoMoves) {
        char captured = state.board[move.toRow][move.toCol];
        
        state.makeMove(move);
        
        // Check safety from the perspective of the side who just completed their turn
        if (!isKingInCheck(state)) {
            legalMoves.push_back(move);
        }
        
        state.unmakeMove(move, captured);
    }
    return legalMoves;
}

bool MoveGenerator::isKingInCheck(const State& state) {
    int kingRow = -1, kingCol = -1;
    // Since makeMove() already toggled turns internally, 
    // our king matches the *opposite* of the active state.isWhiteToMove value.
    char targetKing = (!state.whiteToMove) ? 'K' : 'k';

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (state.board[r][c] == targetKing) {
                kingRow = r;
                kingCol = c;
                break;
            }
        }
        if (kingRow != -1) break;
    }

    // Trace if our king is being actively targeted by our opponent
    return isSquareAttacked(state, kingRow, kingCol, state.whiteToMove);
}

bool MoveGenerator::isSquareAttacked(const State& state, int targetRow, int targetCol, bool byWhite) {
    // 1. Check Horizontal & Vertical vectors (Rooks / Queens)
    for (const auto& dir : pieceMovement::getRookMovement().getDirections()) {
        int r = targetRow + dir.rowOffset;
        int c = targetCol + dir.colOffset;
        while (state.inBounds(r, c)) {
            if (!state.isEmpty(r, c)) {
                char p = state.board[r][c];
                if ((byWhite && std::isupper(p)) || (!byWhite && std::islower(p))) {
                    char type = std::toupper(p);
                    if (type == 'R' || type == 'Q') return true;
                }
                break;
            }
            r += dir.rowOffset; c += dir.colOffset;
        }
    }

    // 2. Check Diagonal vectors (Bishops / Queens / Pawns)
    for (const auto& dir : pieceMovement::getBishopMovement().getDirections()) {
        int r = targetRow + dir.rowOffset;
        int c = targetCol + dir.colOffset;
        bool firstStep = true;
        while (state.inBounds(r, c)) {
            if (!state.isEmpty(r, c)) {
                char p = state.board[r][c];
                if ((byWhite && std::isupper(p)) || (!byWhite && std::islower(p))) {
                    char type = std::toupper(p);
                    if (type == 'B' || type == 'Q') return true;
                    // Check pawn attacks
                    if (firstStep && type == 'P') {
                        if (byWhite && dir.rowOffset == 1) return true;  // White pawns attack "down" the board arrays
                        if (!byWhite && dir.rowOffset == -1) return true; // Black pawns attack "up" the board arrays
                    }
                }
                break;
            }
            firstStep = false;
            r += dir.rowOffset; c += dir.colOffset;
        }
    }

    // 3. Check Knight jumps
    for (const auto& dir : pieceMovement::getKnightMovement().getDirections()) {
        int r = targetRow + dir.rowOffset;
        int c = targetCol + dir.colOffset;
        if (state.inBounds(r, c) && !state.isEmpty(r, c)) {
            char p = state.board[r][c];
            if (((byWhite && std::isupper(p)) || (!byWhite && std::islower(p))) && std::toupper(p) == 'N') {
                return true;
            }
        }
    }

    // 4. Check adjacent King threats
    for (const auto& dir : pieceMovement::getKingMovement().getDirections()) {
        int r = targetRow + dir.rowOffset;
        int c = targetCol + dir.colOffset;
        if (state.inBounds(r, c) && !state.isEmpty(r, c)) {
            char p = state.board[r][c];
            if (((byWhite && std::isupper(p)) || (!byWhite && std::islower(p))) && std::toupper(p) == 'K') {
                return true;
            }
        }
    }

    return false;
}