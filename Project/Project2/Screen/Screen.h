/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Header File
 */

#ifndef SCREEN_H
#define SCREEN_H

#include <cstring>  // C String Library
#include <cstdlib>  // C Standard Library
#include <iostream> // Input Output Library
#include <string>   // String Library
using namespace std;

#include "../Board/Board.h"

class Screen {
private:
    static Screen *scrnIns;
    Board *brdRef;

    Screen(Board *board) : brdRef{board} {};

    /*
     * Utility Functions
     */
    size_t clcLftW(size_t);
    size_t clcRgtW(size_t);

    string getBlnk(size_t, bool);
    string getBlnk(size_t, char);

    void drwBlRw(bool);

    void drClmRw(const char *, bool);
    void drClmRw(const char *, const char *, size_t, bool, char);
    void drClmRw(const char *, const char *, size_t, bool, const PlyrClr &, char = '\0');

    /*
     * Letters
     */
    void drawA(size_t);
    void drawB(size_t);
    void drawC(size_t);
    void drawD(size_t);
    void drawE(size_t);
    void drawF(size_t);
    void drawG(size_t);
    void drawH(size_t);

    void drASCII(const char *[], size_t);

    /*
     * Numbers
     */
    void draw1(size_t);
    void draw2(size_t);
    void draw3(size_t);
    void draw4(size_t);
    void draw5(size_t);
    void draw6(size_t);
    void draw7(size_t);
    void draw8(size_t);
    void draw9(size_t);

    void drwAlNm(char, size_t);

    /*
     * Piece Drawing Functions
     */
    void drwKing(bool, size_t, const PlyrClr &);
    void drwQuen(bool, size_t, const PlyrClr &);
    void drwRook(bool, size_t, const PlyrClr &);
    void drwBshp(bool, size_t, const PlyrClr &);
    void drwKnit(bool, size_t, const PlyrClr &);
    void drwPawn(bool, size_t, const PlyrClr &);

    void drawPce(const Piece *, bool, size_t);

public:
    // Make singleton class, delete constuctor and implicit copy assignment operator overload
    Screen(Screen *) = delete;
    void operator=(Screen &) = delete;

    // Gets and initializes screen instance
    static Screen *getScrn(Board *board = nullptr) {
        if (scrnIns == nullptr) {
            if (board != nullptr) {
                scrnIns = new Screen{board};
            } else {
                cout << "Missing reference to board instance for screen initialization.\n";
                exit(EXIT_FAILURE);
            }
        }
        return scrnIns;
    }

    // Board Drawing Functions
    void drawBrd();
    void clrScrn() { cout << "\033[H\033[2J"; }

    ~Screen() { delete scrnIns; }
};


#endif //SCREEN_H
