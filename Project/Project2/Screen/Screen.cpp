/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Implementation
 */

#include "Screen.h"

Screen *Screen::scrnIns = nullptr;

/*
 * Main Draw Function
 */

void Screen::drawBrd() const {
    static const char *celBrdr{
        "                        +-----------------------+-----------------------+-----------------------+-----------------------+-----------------------+-----------------------+-----------------------+-----------------------+\n"
    };

    // Player 2 Name
    drwName(this->brdRef->getPlyr(PlyrClr::BLACK)->getName());

    // Draw column letters
    for (size_t cRow{2}; cRow < Board::getVtSz() - 1; cRow++) {
        for (size_t bCol{0}; bCol < Board::getHrSz() - 1; bCol++)
            cout << drwAlNm(static_cast<char>(bCol + 64), cRow, 24) << (bCol < Board::getHrSz() - 2 ? "" : "\n");
    }

    // Draw Board
    for (size_t bRow{1}; bRow < Board::getVtSz() - 1; bRow++) {
        // Draw top of cell
        cout << celBrdr;
        for (size_t cellRow{0}; cellRow < 11; cellRow++) {
            // Draw row number
            cout << drwAlNm(static_cast<char>(bRow + 48), cellRow, 24);
            // Draw cells
            for (size_t col{1}; col < Board::getHrSz() - 1; col++)
                if (this->brdRef->getPce(bRow, col) != nullptr)
                    cout << this->brdRef->getPce(bRow, col)->drawPce(cellRow) << (col < Board::getHrSz() - 2 ? "" : "|\n");
                else
                    cout << blnkRow(Coord::cellClr(bRow, col)) << (col < Board::getHrSz() - 2 ? "" : "|\n");
        }
    }
    // Draw bottom of board
    cout << celBrdr << "\n";
    drwName(this->brdRef->getPlyr(PlyrClr::WHITE)->getName());
    // Player 1 Name
}
