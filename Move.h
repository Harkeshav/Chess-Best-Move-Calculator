#pragma once
struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
    char piece;

    // This constructor handles BOTH 4-argument and 5-argument creations perfectly
    Move(int fR, int fC, int tR, int tC, char p = ' ')
        : fromRow(fR), fromCol(fC), toRow(tR), toCol(tC), piece(p) {}
};