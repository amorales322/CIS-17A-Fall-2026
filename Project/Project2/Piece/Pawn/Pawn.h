/*
 * File: Pawn.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Pawn Class Header File
 */

#ifndef PAWN_H
#define PAWN_H

#include "../Piece.h"
#include "../../ASCII/ASCII.h"


class Pawn : public Piece {
public:
    Pawn(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::PAWN, row, col} {}

    char *drawPce(size_t) final;
};


#endif //PAWN_H
