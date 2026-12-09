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
#include "../ASCII/ASCII.h"
#include "../Board/Board.h"

// Forward Declaration
class Board;

class Piece {
protected:
    const PieceID pieceID;
    PlyrClr pceClr;
    bool fstMove;
    Coord loc;

    virtual Array getMves(const Board *, bool, bool, PlyrClr) const = 0;

    /*
     * Move Calculation Functions
     *
     * These Functions have three modes
     * 1. Default mode: Returns an array of all positions the piece can move to along a path
     * 2. Target Mode Enabled: Searches along the specified path and returns an array of all enemy piece positions that can reach the initial position
     * 3. Target & Interpose Mode Enabled: Searches along the specified path and returns an array of all player piece positions that can reach the initial position
     *
     * Returns: Array of all piece positions that can reach the initial location
     */
    Array pthMov(const Board *, bool, bool, PlyrClr, const PieceID [2], const Coord [], size_t) const;
    Array specMov(const Board *, bool, bool, PlyrClr, PieceID, const Coord [], size_t) const;

    Array lineMov(const Board *, bool, bool, PlyrClr = PlyrClr::NONE) const;
    Array diagMov(const Board *, bool, bool, PlyrClr = PlyrClr::NONE) const;
    Array kingMov(const Board *, bool, bool, PlyrClr = PlyrClr::NONE) const;
    Array pawnMov(const Board *, bool, bool, PlyrClr = PlyrClr::NONE) const;
    Array knitMov(const Board *, bool, bool, PlyrClr = PlyrClr::NONE) const;
    Array castle(const Board *) const;

    /*
     * Determines if the specified space is safe.
     * This function has two modes:
     * 1. Interpose Mode Disabled: Calculates if any of the enemy's pieces can reach the target location
     * 2. Interpose Mode Enabled: Calculates if any of the players pieces can reach the target location
     *
     * Returns: If the specified space is safe & array of pieces that can reach the target location
     */

    bool sfeSpce(const Board *, bool, Array *) const;

    bool vldMove(const Board *, const Coord &) const;
    bool tgtChk(bool, const Piece *, PlyrClr) const;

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
    const char *getName(bool = false) const;

    void updLoc(const Coord &l) {
        this->loc = l;
        this->fstMove = false;
    }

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
    virtual char *drawPce(size_t) const = 0;

    /*
     * Piece Move Calculation function
     */
    Array clcMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player = PlyrClr::NONE) const {
        return this->getMves(board, tgtMode, intrpse, player);
    }

    /*
     * Determines which spaces are safe for a king to move to and the location(s) of piece(s) that are putting the king in check
     *
     * Returns: Array of safe spaces a king can move to, or an empty array if none exist
     */
    Array sfeMves(const Board *, Array *) const;

    /*
     * Walks the path between the king piece and the checking piece, checks if any piece can interpose between the two pieces, and saves the location(s) of the pieces
     *
     * Ignores:
     * Pawn: A piece cannot interpose between adjacent pieces
     * Knight: Can jump over other pieces
     * Surrounding Spaces: A piece cannot interpose between two adjacent pieces
     *
     * Returns: false if there is no straight line path between the king piece and the enemy piece
     */
    bool pceIntr(const Board *, const Coord &enmyPos, Array *canIPos, Array *iposWhr) const;

    /*
     * Determines if the specified space is safe.
     *
     * Returns: If the specified space is safe
     */
    bool sfeSpce(const Board *) const;

    virtual ~Piece() = default;
};

#endif
