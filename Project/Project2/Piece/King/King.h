/*
 * File: King.h
 * Author: Anthony Morales
 * Created on December 4, 2026, 2:30 PM
 * Purpose: King Class Header File
 */

#ifndef KING_H
#define KING_H

#include "../Piece.h"


class King : public Piece {
protected:
    Array getMves(const Board *, bool, bool, PlyrClr) const final;

public:
    King(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::KING, row, col} {}

    char *drawPce(size_t) const final;
};


#endif //KING_H
