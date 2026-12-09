/*
 * File: Queen.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:10 PM
 * Purpose: Queen Class Header File
 */

#ifndef QUEEN_H
#define QUEEN_H

#include "../Piece.h"


class Queen : public Piece {
protected:
    Array getMves(const Board *, bool, bool, PlyrClr) const final;

public:
    Queen(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::QUEEN, row, col} {}

    char *drawPce(size_t) const final;
};


#endif //QUEEN_H
