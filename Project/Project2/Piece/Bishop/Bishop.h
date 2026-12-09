/*
 * File: Bishop.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Bishop Class Header File
 */

#ifndef BISHOP_H
#define BISHOP_H

#include "../Piece.h"


class Bishop : public Piece {
protected:
    Array getMves(const Board *, bool, bool, PlyrClr) const final;

public:
    Bishop(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::BISHOP, row, col} {}

    char *drawPce(size_t) const final;
};


#endif //BISHOP_H
