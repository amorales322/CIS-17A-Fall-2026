/*
 * File:   Board.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Header File
 */

#ifndef BOARD_H
#define BOARD_H

#include <climits> // C Numeric Limits Library


#include "../Player/Player.h"
#include "../Player/PlyrClr.h"
#include "../Coord/Coord.h"
#include "../FileUtil/fileUtil.h"
#include "../Array/Array.h"

// Forward Declaration
class Piece;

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

public:
    /*
     * Constructor
     */
    Board() = delete;

    Board(Player *, Player *);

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
    bool isStlm() const { return this->stlemte; }
    bool isDedPs() const { return this->deadPos; }

    Player *getPlyr(const PlyrClr who) const { return who == PlyrClr::WHITE ? this->white : this->black; }
    Coord gtKngPs(const PlyrClr who) const { return who == PlyrClr::WHITE ? this->wKngPos : this->bKngPos; }


    void setTrn(const PlyrClr who) { this->whoTurn = who; }
    void setChk(const PlyrClr who) { this->check = who; }
    void setCkmt(const PlyrClr who) { this->chkmte = who; }
    void setSurr(const PlyrClr who) { this->surndr = who; }
    void setExit(const PlyrClr who) { this->exitGme = who; }
    void setStlm(const bool isStlm) { this->stlemte = isStlm; }
    void stKngPs(const PlyrClr who, const Coord &newPos) { (who == PlyrClr::WHITE ? this->wKngPos : this->bKngPos) = newPos; }

    /*
     * Operator Overloads
     */
    friend fstream &operator<<(fstream &, Board *);

    friend fstream &operator>>(fstream &, Board *);

    friend ostream &operator<<(ostream &, Board *);

    /*
     * Piece Functions
     */
    Piece *getPce(const Coord &coord) const { return getPce(coord.getRow(), coord.getCol()); }

    Piece *getPce(const size_t row, const size_t col) const {
        return this->board[row][col] != nullptr ? this->board[row][col] : nullptr;
    }

    void mvePce(const Coord &, const Coord &);

    void pmtePce(const Coord &);


    /*
     * Board State Checking Functions
     */
    // Checking for Dead Position
    void chkDPos();

    void chkStlm();

    /*
     * Calculates a straight line path between two points. Bounds default to exclusive.
     *
     * Returns: Empty array if there is no straight line path between the two points, or an array of all points along the path.
     */
    Array calcPth(const Coord &, const Coord &, bool = false) const;

    Coord walkPth(const Coord &, char, char) const;

    /*
     * Determines if the direct path between two points is a straight line and if there is no obstructions along the path
     */
    bool unObPth(const Coord &, const Coord &) const;


    /*
     * Utility Functions
     */
    void rstBrd();


    /*
     * Deallocator
     */
    ~Board();
};

#endif
