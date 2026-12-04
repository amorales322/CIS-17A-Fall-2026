/*
 * File: Piece.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 5:27 PM
 * Purpose: Piece Class Header File
 */

#ifndef PIECE_H
#define PIECE_H

#include "PieceID.h"
#include "../Player/PlyrClr.h"

#include <fstream>  // File Stream Library
#include <iostream> // Input Output Library
using namespace std;

class Piece {
private:
    PieceID pieceID;
    bool empty;
    PlyrClr pceClr;
    bool fstMove;

public:
    /*
     * Allocators
     */
    Piece() : pieceID{PieceID::EMPTY}, empty{true}, pceClr{PlyrClr::NONE}, fstMove{true} {}

    Piece(const PlyrClr pceClr, const PieceID pieceID) : pieceID{pieceID}, empty{false}, pceClr{pceClr}, fstMove{true} {}

    /*
     * Getters/Setters
     */
    bool isEmpty() const { return empty; }
    PieceID pceType() const { return pieceID; }
    PlyrClr whosPce() const { return pceClr; }
    bool isFstMv() const { return fstMove; }

    void setFstM(const bool isFstMv) { fstMove = isFstMv; }

    const char *getName(bool = false) const;

    /*
     * Operator Overloads
     */
    friend fstream &operator<<(fstream &, Piece *);

    friend fstream &operator>>(fstream &, Piece *);

    /*
     * Miscellaneous Functions
     */
    void pmtePce();
};

#endif
