#pragma once
#include "State.h"
#include <chrono>

class Search {
public:
    static constexpr int INFINITY_SCORE = 500000;

    // The new primary entry point: Searches for exactly 'timeLimitMs' milliseconds
    static Move findBestMoveTimeBounded(State& state, int timeLimitMs);

    // Keep the old fixed-depth search, but we will use it as a helper
    static Move findBestMove(State& state, int depth);

private:
    static int alphaBeta(State& state, int depth, int alpha, int beta, bool isMaximizing);

    // Time management variables
    static std::chrono::steady_clock::time_point searchStartTime;
    static int searchTimeLimitMs;
    static bool abortSearch;
    static int nodesEvaluated;

    static void checkTime();
};