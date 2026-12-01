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
#include "../Screen/Screen.h"
#include "../FileUtil/fileUtil.h"

#include <fstream>  // File Stream Library
#include <iostream> // Input Output Library
using namespace std;

class Piece {
private:
    PieceID pieceID;
    bool empty;
    PlyrClr pceClr;
    bool fstMove;

    /*
     * Piece Drawing Functions
     */
    void drwKing(bool, size_t, const PlyrClr &) const;

    void drwQuen(bool, size_t, const PlyrClr &) const;

    void drwRook(bool, size_t, const PlyrClr &) const;

    void drwBshp(bool, size_t, const PlyrClr &) const;

    void drwKnit(bool, size_t, const PlyrClr &) const;

    void drwPawn(bool, size_t, const PlyrClr &) const;

public:
    /*
     * Allocators
     */
    Piece() : pieceID{PieceID::EMPTY}, empty{true}, pceClr{PlyrClr::NONE}, fstMove{true} {}

    Piece(const PlyrClr pceClr, const PieceID pieceID) : pieceID{pieceID}, empty{true}, pceClr{pceClr}, fstMove{true} {}

    /*
     * Getters/Setters
     */
    bool isEmpty() const { return empty; }
    PieceID pceType() const { return pieceID; }
    PlyrClr whosPce() const { return pceClr; }
    bool isFstMv() const { return fstMove; }

    /*
     * Operator Overloads
     */
    friend fstream &operator<<(fstream &, Piece *);

    friend fstream &operator>>(fstream &, Piece *);

    /*
     * Miscellaneous Functions
     */
    void pmtePce();

    void drawPce(bool, size_t) const;
};

#endif
