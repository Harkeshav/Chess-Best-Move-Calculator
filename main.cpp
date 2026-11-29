#include "State.h"
#include "Evaluation.h"
#include "Search.h"
#include <iostream>
void printAlgebraicMove(Move m) {
    if (m.fromRow == -1) {
        std::cout << "No Legal Moves (Game Over)\n";
        return;
    }
    char fromColChar = 'a' + m.fromCol;
    char toColChar = 'a' + m.toCol;
    std::cout << "Best Found Move: " << fromColChar << (8 - m.fromRow) 
              << " -> " << toColChar << (8 - m.toRow) << "\n";
}

int main() {
    State game; 
    game.printBoard();

    // Give the engine exactly 2000 milliseconds (2 seconds) to think
    int timeLimit = 2000; 
    
    std::cout << "\nEngine has " << timeLimit << "ms to find the best move...\n";
    Move best = Search::findBestMoveTimeBounded(game, timeLimit);
    
    char fromColChar = 'a' + best.fromCol;
    char toColChar = 'a' + best.toCol;
    std::cout << "Absolute Best Move Found: " << fromColChar << (8 - best.fromRow) 
              << " -> " << toColChar << (8 - best.toRow) << "\n";

    return 0;
}
