#pragma once
#include "State.h"
#include <vector>

// Forward declaration so the header knows State exists without circular includes
class State; 

// A simple structure representing row/col movement coordinates
struct Direction {
    int rowOffset;
    int colOffset;
};

// Encapsulates the movement type (sliding vs stepping) and directions for pieces
class MovementDescriptor {
public:
    MovementDescriptor(bool sliding, const std::vector<Direction>& dirs)
        : isSliding(sliding), directions(dirs) {}

    bool sliding() const { return isSliding; }
    const std::vector<Direction>& getDirections() const { return directions; }

private:
    bool isSliding;
    std::vector<Direction> directions;
};

// The core Move Generator Class
class MoveGenerator {
public:
    static std::vector<Move> generateLegalMoves(State& state);

private:
    // Helper status checks
    static bool isEmpty(const State& state, int r, int c);
    static bool isEnemy(const State& state, int r, int c);

    // Route processors
    static void getPseudoMovesForSquare(State& state, int r, int c, std::vector<Move>& moves);
    static void generateSlidingMoves(State& state, int r, int c, const MovementDescriptor& desc, std::vector<Move>& moves);
    static void generateSteppingMoves(State& state, int r, int c, const MovementDescriptor& desc, std::vector<Move>& moves);
    static void generatePawnMoves(State& state, int r, int c, std::vector<Move>& moves);
    static void addCastlingMoves(State& state, int r, int c, std::vector<Move>& moves);
    // Safety verification systems
    static std::vector<Move> filterLegalMoves(State& state, const std::vector<Move>& pseudoMoves);
    static bool isKingInCheck(const State& state);
    static bool isSquareAttacked(const State& state, int targetRow, int targetCol, bool byWhite);
};