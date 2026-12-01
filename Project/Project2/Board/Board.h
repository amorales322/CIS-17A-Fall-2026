/*
 * File:   Board.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Header File
 */

#ifndef BOARD_H
#define BOARD_H

#include "../Piece/Piece.h"
#include "../Player/Player.h"
#include "../Player/PlyrClr.h"
#include "../Coord/Coord.h"
#include "../fileUtil.h"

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
     * Allocators/Deallocators
     */
    void alocPce();

    void dealloc(Piece ***, size_t, size_t);

public:
    Board();

    /*
     * Getters/Setters
     */
    unsigned char getVtSz() const { return VERTSZE; }
    unsigned char getHrSz() const { return HORZNSZ; }
    PlyrClr whosTrn() const { return this->whoTurn; }
    PlyrClr whoChk() const { return this->check; }
    PlyrClr whoCkmt() const { return this->chkmte; }
    PlyrClr whoSurr() const { return this->surndr; }
    PlyrClr whoExit() const { return this->exitGme; }

    Player *getWhte() const { return this->white; }
    Player *getBlck() const { return this->black; }

    bool isStlm() const { return this->stlemte; }
    bool isDedPs() const { return this->deadPos; }

    void setTrn(const PlyrClr who) { this->whoTurn = who; }
    void setChk(const PlyrClr who) { this->check = who; }
    void setCkmt(const PlyrClr who) { this->chkmte = who; }
    void setSurr(const PlyrClr who) { this->surndr = who; }
    void setExit(const PlyrClr who) { this->exitGme = who; }

    void setStlm(const bool isStlm) { this->stlemte = isStlm; }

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

    Piece *getPce(const Coord &) const;

    Piece *getPce(size_t, size_t) const;

    void mvePce(const Coord &, const Coord &);

    const char *getName(const Coord &, bool = false) const;

    const char *getName(size_t, size_t, bool = false) const;

    // Checking for Dead Position
    void chkDPos();

    /*
     * Move Validation Functions
     */
    bool isOOB(const Coord &) const;

    bool isOOB(size_t, size_t) const;

    /*
     * Deallocator
     */
    ~Board();
};

/*
 * Printing
 */
void drawBrd(const Board *);

void clrScrn();

#endif
