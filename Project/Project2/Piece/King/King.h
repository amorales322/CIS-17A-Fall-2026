/*
 * File: King.h
 * Author: Anthony Morales
 * Created on December 4, 2026, 2:30 PM
 * Purpose: King Class Header File
 */

#ifndef KING_H
#define KING_H

#include "../Piece.h"
#include "../../ASCII/ASCII.h"


class King : public Piece {
public:
    King(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::KING, row, col} {}

    char *drawPce(size_t) final;
};


#endif //KING_H
