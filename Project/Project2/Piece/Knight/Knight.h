/*
 * File: Knight.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Knight Class Header File
 */

#ifndef KNIGHT_H
#define KNIGHT_H

#include "../Piece.h"


class Knight : public Piece {
protected:
    Array getMves(const Board *, bool, bool, PlyrClr) const final;

public:
    Knight(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::KNIGHT, row, col} {}

    char *drawPce(size_t) const final;
};


#endif //KNIGHT_H
