#include "Evaluation.h"
#include "State.h"
#include <cctype>

class EvaluationWeights {
public:
    static int getPieceValue(char piece) {
        char upperPiece = std::toupper(piece);
        switch (upperPiece) {
            case 'P': return 100;
            case 'N': return 320;
            case 'B': return 330;
            case 'R': return 500;
            case 'Q': return 900;
            case 'K': return 20000;
            default:  return 0;
        }
    }

    // A positional table that rewards Pawns for marching forward and occupying the center
    // Values are defined from White's perspective (Row 0 is White's back rank, Row 7 is White's promotion rank)
    static int getPawnPositionalBonus(int r, int c) {
        static const int pawnTable[8][8] = {
        { 0,  0,  0,  0,  0,  0,  0,  0}, // Row 8 (Unreachable/Promotion)
        {20, 20, 20, 20, 20, 20, 20, 20}, // Row 7 
        {10, 10, 20, 30, 30, 20, 10, 10}, // Row 6
        { 5,  5, 10, 25, 25, 10,  5,  5}, // Row 5
        { 0,  0,  0, 20, 20,  0,  0,  0}, // Row 4 (Center squares)
        { 5, -5,-10,  0,  0,-10, -5,  5}, // Row 3
        { 5, 10, 10,-20,-20, 10, 10,  5}, // Row 2
        { 0,  0,  0,  0,  0,  0,  0,  0}  // Row 1 (Starting back rank)
    };
    return pawnTable[r][c];
    }

    // A positional table that rewards Knights for staying centered and penalizes them on the rim
    static int getKnightPositionalBonus(int r, int c) {
        static const int knightTable[8][8] = {
            {-50,-40,-30,-30,-30,-30,-40,-50},
            {-40,-20,  0,  0,  0,  0,-20,-40},
            {-30,  0, 10, 15, 15, 10,  0,-30},
            {-30,  5, 15, 20, 20, 15,  5,-30},
            {-30,  0, 15, 20, 20, 15,  0,-30},
            {-30,  5, 10, 15, 15, 10,  5,-30},
            {-40,-20,  0,  5,  5,  0,-20,-40},
            {-50,-40,-30,-30,-30,-30,-40,-50}
        };
        return knightTable[r][c];
    }
};

int Evaluation::evaluate(const State& state) {
    int totalScore = 0;

    for (int r = 0; r < 8; ++r) {
        for (int c = 0; c < 8; ++c) {
            if (state.isEmpty(r, c)) continue;

            char piece = state.board[r][c];
            int value = EvaluationWeights::getPieceValue(piece);
            int positionalBonus = 0;

            char type = std::toupper(piece);
            
            // Calculate positional values depending on perspective
            if (std::isupper(piece)) {
                // White pieces read the array from top-to-bottom indices
                if (type == 'P') positionalBonus = EvaluationWeights::getPawnPositionalBonus(r, c);
                if (type == 'N') positionalBonus = EvaluationWeights::getKnightPositionalBonus(r, c);
                
                totalScore += (value + positionalBonus);
            } else {
                // Black pieces are mirrored vertically to score their forward movement accurately
                int flippedRow = 7 - r; 
                if (type == 'P') positionalBonus = EvaluationWeights::getPawnPositionalBonus(flippedRow, c);
                if (type == 'N') positionalBonus = EvaluationWeights::getKnightPositionalBonus(flippedRow, c);
                
                totalScore -= (value + positionalBonus);
            }
        }
    }
    return totalScore;
}