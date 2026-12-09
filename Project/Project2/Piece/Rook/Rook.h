/*
 * File: Rook.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Rook Class Header File
 */

#ifndef ROOK_H
#define ROOK_H

#include "../Piece.h"


class Rook : public Piece {
protected:
    Array getMves(const Board *, bool, bool, PlyrClr) const final;

public:
    Rook(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::ROOK, row, col} {}

    char *drawPce(size_t) const final;
};


#endif //ROOK_H
