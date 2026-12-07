/*
 * File: Rook.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Rook Class Header File
 */

#ifndef ROOK_H
#define ROOK_H

#include "../Piece.h"
#include "../../ASCII/ASCII.h"


class Rook : public Piece {
public:
    Rook(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::ROOK, row, col} {}

    char *drawPce(size_t) final;
};


#endif //ROOK_H
