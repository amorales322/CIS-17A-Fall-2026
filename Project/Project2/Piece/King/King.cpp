/*
 * File: King.cpp
 * Author: Anthony Morales
 * Created on December 4, 2026, 2:30 PM
 * Purpose: King Class Implementation
 */

#include "King.h"

static char *drwKing(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{".::.", "_::_", "_/____\\_", "\\######/", "\\####/", "(____)", "|##|", "(##)", "/####\\", "(######)", "(########)", "/________\\"};
    static const char *BLACK[]{".::.", "_::_", "_/____\\_", "\\      /", "\\____/", "(____)", "|  |", "(__)", "/    \\", "(______)", "(________)", "/________\\"};
    if (row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row] : BLACK[row], light);
    return blnkRow(light);
}

char *King::drawPce(const size_t cellRow) {
    return drwKing(this->getLoc().cellClr(), cellRow, this->pceClr);
}
