/*
 * File:   Board.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Header File
 */

#ifndef BOARD_H
#define BOARD_H

#include <climits> // C Numeric Limits Library

#include "../Piece/Piece.h"
#include "../Player/Player.h"
#include "../Player/PlyrClr.h"
#include "../Coord/Coord.h"
#include "../FileUtil/fileUtil.h"
#include "../Array/Array.h"

class Board {
private:
    PlyrClr whoTurn;
    PlyrClr check;
    PlyrClr chkmte;
    PlyrClr surndr;
    PlyrClr exitGme;

    bool stlemte;
    bool deadPos;

    // Two-dimensional array of pointers to piece structures (heap-allocated/dynamic)
    Piece ***board;

    Player *white;
    Player *black;

    Coord wKngPos;
    Coord bKngPos;

    static const unsigned char VERTSZE{10};
    static const unsigned char HORZNSZ{10};

    /*
     * Utility Allocator/Deallocator Functions
     */
    Piece ***alocNul();

    Piece ***alocEmp(Piece *** = nullptr);

    void dealloc(Piece ***);

    Piece ***alocPce();

public:
    /*
     * Constructor
     */
    Board() = delete;

    Board(Player *white, Player *black) : whoTurn{PlyrClr::WHITE}, check{PlyrClr::NONE}, chkmte{PlyrClr::NONE}, surndr{PlyrClr::NONE}, exitGme{PlyrClr::NONE}, stlemte{false},
                                          deadPos{false}, board{this->alocPce()}, white{white}, black{black}, wKngPos{Coord{8, 5}}, bKngPos{Coord{1, 5}} {}

    /*
     * Getters/Setters
     */
    static unsigned char getVtSz() { return VERTSZE; }
    static unsigned char getHrSz() { return HORZNSZ; }

    PlyrClr whosTrn() const { return this->whoTurn; }
    PlyrClr whoChk() const { return this->check; }
    PlyrClr whoCkmt() const { return this->chkmte; }
    PlyrClr whoSurr() const { return this->surndr; }
    PlyrClr whoExit() const { return this->exitGme; }
    Player *getPlyr(PlyrClr) const;
    Coord gtKngPs(PlyrClr) const;
    bool isStlm() const { return this->stlemte; }
    bool isDedPs() const { return this->deadPos; }

    void setTrn(const PlyrClr who) { this->whoTurn = who; }
    void setChk(const PlyrClr who) { this->check = who; }
    void setCkmt(const PlyrClr who) { this->chkmte = who; }
    void setSurr(const PlyrClr who) { this->surndr = who; }
    void setExit(const PlyrClr who) { this->exitGme = who; }
    void setStlm(const bool isStlm) { this->stlemte = isStlm; }

    void stKngPs(PlyrClr, const Coord &);

    /*
     * Operator Overloads
     */
    friend fstream &operator<<(fstream &, Board *);

    friend fstream &operator>>(fstream &, Board *);

    friend ostream &operator<<(ostream &, Board *);

    /*
     * Utility Functions
     */
    void rstBrd();

    Piece *getPce(const Coord &coord) const { return getPce(coord.getRow(), coord.getCol()); }
    Piece *getPce(const size_t row, const size_t col) const { return this->board[row][col]; }

    void mvePce(const Coord &, const Coord &);

    const char *getName(const Coord &coord, const bool captlze = false) const { return getName(coord.getRow(), coord.getCol(), captlze); }

    const char *getName(size_t, size_t, bool = false) const;

    // Checking for Dead Position
    void chkDPos();

    /*
     * Move Validation Functions
     */
    bool isOOB(const Coord &) const;

    bool isOOB(size_t, size_t) const;

    /*
     * Move Calculation Functions
     */

    /*
     * Returns an array of all positions the piece can move to
     * King move does not need interpose mode because:
     * 1. A piece cannot interpose between adjacent pieces
     */
    Array kingMov(bool, const Coord &, PlyrClr = PlyrClr::NONE);

    /*
     * These Functions have three modes
     * 1. Default mode: Returns an array of all positions the piece can move to along a path
     * 2. Target Mode Enabled: Searches along the specified path and returns an array of all enemy piece positions that can reach the initial position
     * 3. Target & Interpose Mode Enabled: Searches along the specified path and returns an array of all player piece positions that can reach the initial position
     *
     * Returns: Array of all piece positions that can reach the initial location
     */
    Array lineMov(bool, bool, const Coord &, PlyrClr = PlyrClr::NONE);

    Array diagMov(bool, bool, const Coord &, PlyrClr = PlyrClr::NONE);

    Array knitMov(bool, bool, const Coord &, PlyrClr = PlyrClr::NONE);

    Array pawnMov(bool, bool, const Coord &, PlyrClr = PlyrClr::NONE);

    Array pthMov(bool, bool, const Coord &, PlyrClr, const PieceID [2], const Coord [], size_t);
    Array specMov(bool, bool, const Coord &, PlyrClr, PieceID, const Coord [], size_t);

    // Target & Interpose modes not needed, castling only applies to the king
    void castle(const Coord &, Array *);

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
    bool pceIntr(const Coord &kingPos, const Coord &enmyPos, Array *canIPos, Array *iposWhr, const PlyrClr &);


    /*
     * Determines if the specified space is safe.
     * This function has two modes:
     * 1. Interpose Mode Disabled: Calculates if any of the enemy's pieces can reach the target location
     * 2. Interpose Mode Enabled: Calculates if any of the players pieces can reach the target location
     *
     * Returns: If the specified space is safe & array of pieces that can reach the target location
     */

    bool sfeSpce(const Coord &, bool, Array *, const PlyrClr &);

    /*
     * Determines if the specified space is safe.
     *
     * Returns: If the specified space is safe
     */
    bool sfeSpce(const Coord &, const PlyrClr &);

    /*
     * Determines which spaces are safe for a king to move to and the location(s) of piece(s) that are putting the king in check
     *
     * Returns: Array of safe spaces a king can move to, or an empty array if none exist
     */
    Array *sfeMves(const Coord &, Array *);

    Array *sfeMves(const Coord &);

    void chkStlm();

    /*
     * Calculates a straight line path between two points. Bounds default to exclusive.
     *
     * Returns: Empty array if there is no straight line path between the two points, or an array of all points along the path.
     */
    Array *calcPth(const Coord &, const Coord &, bool = false);

    Coord walkPth(const Coord &, char, char);


    /*
     * Determines if the direct path between two points is a straight line and if there is no obstructions along the path
     */
    bool unObPth(const Coord &, const Coord &);

    /*
     * Checks a specific move against an array of valid positions to move to.
     */
    bool vldMove(const Coord &, const Array *);

    /*
     * Checks if a piece can move to a new position.
     */
    bool vldPcMv(const Piece *, const Coord &);

    /*
     * Check used for target mode.
     */
    bool tgtChk(bool, const Piece *, const Piece *, const PlyrClr &);

    /*
     * Deallocator
     */
    ~Board();
};

#endif
