#include "Search.h"
#include "MoveGenerator.h"
#include "Evaluation.h"
#include "State.h"
#include <chrono>
#include <algorithm>
#include <iostream>

bool Search::abortSearch = false;
int Search::nodesEvaluated = 0;
int Search::searchTimeLimitMs = 0;
std::chrono::steady_clock::time_point Search::searchStartTime;

void Search::checkTime() {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime - searchStartTime).count();
    if (elapsed >= searchTimeLimitMs) {
        abortSearch = true;
    }
}

Move Search::findBestMoveTimeBounded(State& state, int timeLimitMs) {
    searchStartTime = std::chrono::steady_clock::now();
    searchTimeLimitMs = timeLimitMs;
    abortSearch = false;
    nodesEvaluated = 0;

    Move bestMoveOverall = {-1, -1, -1, -1, ' '};
    
    // Iterative Deepening Loop: Go up to an arbitrarily high depth (e.g., 50)
    for (int currentDepth = 1; currentDepth <= 50; ++currentDepth) {
        Move bestMoveForThisDepth = findBestMove(state, currentDepth);

        // If time ran out during the search, the result is corrupted. 
        // Discard it and break out of the loop.
        if (abortSearch) {
            std::cout << "Time's up! Aborted during depth " << currentDepth << ".\n";
            break; 
        }

        // If we finished the depth safely, lock in the move
        bestMoveOverall = bestMoveForThisDepth;
        std::cout << "Depth " << currentDepth << " completed safely.\n";

        // If it's a game-over move, no need to search deeper
        if (bestMoveOverall.fromRow == -1) break; 
    }

    return bestMoveOverall;
}

Move Search::findBestMove(State& state, int depth) {
    std::vector<Move> legalMoves = MoveGenerator::generateLegalMoves(state);
    
    // If no moves exist, it's either checkmate or stalemate
    if (legalMoves.empty()) {
        return {-1, -1, -1, -1}; 
    }

    Move bestMoveSoFar = legalMoves[0];
    int alpha = -INFINITY_SCORE;
    int beta = INFINITY_SCORE;

    if (state.whiteToMove) {
        int maxEval = -INFINITY_SCORE;
        for (const auto& move : legalMoves) {
            char captured = state.board[move.toRow][move.toCol];
            state.makeMove(move);
            
            // Search down the tree
            int eval = alphaBeta(state, depth - 1, alpha, beta, false);
            
            state.unmakeMove(move, captured);

            if (eval > maxEval) {
                maxEval = eval;
                bestMoveSoFar = move;
            }
            alpha = std::max(alpha, eval);
        }
    } else {
        int minEval = INFINITY_SCORE;
        for (const auto& move : legalMoves) {
            char captured = state.board[move.toRow][move.toCol];
            state.makeMove(move);
            
            // Search down the tree
            int eval = alphaBeta(state, depth - 1, alpha, beta, true);
            
            state.unmakeMove(move, captured);

            if (eval < minEval) {
                minEval = eval;
                bestMoveSoFar = move;
            }
            beta = std::min(beta, eval);
        }
    }

    return bestMoveSoFar;
}

int Search::alphaBeta(State& state, int depth, int alpha, int beta, bool isMaximizing) {
    nodesEvaluated++;
    if (nodesEvaluated % 10000 == 0) {
        checkTime();
    }
    
    // 2. If the abort flag is tripped, immediately collapse the search tree
    if (abortSearch) {
        return 0; // Return a dummy score; this branch will be discarded anyway
    }

    // Base Case
    if (depth == 0) {
        return Evaluation::evaluate(state);
    }

    std::vector<Move> legalMoves = MoveGenerator::generateLegalMoves(state);

    // Terminal Node Handling (Checkmate / Stalemate)
    if (legalMoves.empty()) {
        // Check if King is in check to see if it's checkmate or stalemate
        // (If we have no moves and our turn just started, we are trapped)
        // We look relative to who is active
        return isMaximizing ? -INFINITY_SCORE + (10 - depth) : INFINITY_SCORE - (10 - depth);
    }

    if (isMaximizing) {
        int maxEval = -INFINITY_SCORE;
        for (const auto& move : legalMoves) {
            char captured = state.board[move.toRow][move.toCol];
            state.makeMove(move);
            
            int eval = alphaBeta(state, depth - 1, alpha, beta, false);
            
            state.unmakeMove(move, captured);
            
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            
            // Alpha-Beta Cutoff
            if (beta <= alpha) {
                break; 
            }
        }
        return maxEval;
    } else {
        int minEval = INFINITY_SCORE;
        for (const auto& move : legalMoves) {
            char captured = state.board[move.toRow][move.toCol];
            state.makeMove(move);
            
            int eval = alphaBeta(state, depth - 1, alpha, beta, true);
            
            state.unmakeMove(move, captured);
            
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            
            // Alpha-Beta Cutoff
            if (beta <= alpha) {
                break; 
            }
        }
        return minEval;
    }
}