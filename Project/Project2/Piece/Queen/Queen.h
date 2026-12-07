/*
 * File: Queen.h
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:10 PM
 * Purpose: Queen Class Header File
 */

#ifndef QUEEN_H
#define QUEEN_H

#include "../Piece.h"
#include "../../ASCII/ASCII.h"


class Queen : public Piece {
public:
    Queen(const PlyrClr pceClr, const char row, const char col) : Piece{pceClr, PieceID::QUEEN, row, col} {}

    char *drawPce(size_t) final;
};


#endif //QUEEN_H
