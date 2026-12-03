/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Header File
 */

#ifndef SCREEN_H
#define SCREEN_H

#include <cstdlib>  // C Standard Library
#include <iostream> // Input Output Library
using namespace std;

#include "../Board/Board.h"
#include "../ASCII/ASCII.h"

class Screen {
private:
    static Screen *scrnIns;
    Board *brdRef;

    Screen(Board *board) : brdRef{board} {};

    /*
     * Piece Drawing Functions
     */
    char *drwKing(bool, size_t, const PlyrClr &);
    char *drwQuen(bool, size_t, const PlyrClr &);
    char *drwRook(bool, size_t, const PlyrClr &);
    char *drwBshp(bool, size_t, const PlyrClr &);
    char *drwKnit(bool, size_t, const PlyrClr &);
    char *drwPawn(bool, size_t, const PlyrClr &);

    char *drawPce(size_t, size_t, size_t);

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
