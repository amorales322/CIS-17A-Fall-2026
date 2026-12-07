/*
 * File: Knight.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Knight Class Header File
 */

#ifndef KNIGHT_H
#define KNIGHT_H

#include "../Piece.h"
#include "../../ASCII/ASCII.h"


class Knight : public Piece {
public:
    Knight(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::KNIGHT, row, col} {}

    char *drawPce(size_t) final;
};


#endif //KNIGHT_H
