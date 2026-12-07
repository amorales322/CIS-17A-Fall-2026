/*
 * File: Piece.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 5:27 PM
 * Purpose: Piece Class Header File
 */

#ifndef PIECE_H
#define PIECE_H

#include <fstream>  // File Stream Library
#include <iostream> // Input Output Library
using namespace std;

#include "PieceID.h"
#include "../Player/PlyrClr.h"
#include "../Coord/Coord.h"
#include "../Array/Array.h"

class Piece {
protected:
    PieceID pieceID;
    PlyrClr pceClr;
    bool fstMove;
    Coord loc;

public:
    /*
     * Allocators
     */

    Piece(const PlyrClr pceClr, const PieceID pieceID, const char row, const char col) : pieceID{pieceID}, pceClr{pceClr}, fstMove{true}, loc{Coord{row, col}} {}

    /*
     * Getters/Setters
     */
    PieceID pceType() const { return pieceID; }
    PlyrClr whosPce() const { return pceClr; }
    bool isFstMv() const { return fstMove; }
    Coord getLoc() const { return loc; }

    void setFstM(const bool isFstMv) { fstMove = isFstMv; }
    void setLoc(const Coord &l) { this->loc = l; }

    const char *getName(bool = false) const;

    /*
     * Operator Overloads
     */
    // Todo: Rewrite to account for coord
    friend fstream &operator<<(fstream &, Piece *);

    // Todo: Rewrite to account for coord
    friend fstream &operator>>(fstream &, Piece *);

    /*
     * Abstract Piece Drawing Function
     */
    virtual char *drawPce(size_t) = 0;

    /*
     * Miscellaneous Functions
     */
    void pmtePce();

    virtual ~Piece() = default;
};

#endif
