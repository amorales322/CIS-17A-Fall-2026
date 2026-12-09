/*
 * File: Queen.cpp
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:10 PM
 * Purpose: Queen Class Implementation
 */

#include "Queen.h"

static char *drwQuen(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_()_", "_/____\\_", "\\######/", "\\####/", "(____)", "|##|", "(##)", "/####\\", "(######)", "(########)", "/________\\"};
    static const char *BLACK[]{"_()_", "_/____\\_", "\\      /", "\\____/", "(____)", "|  |", "(__)", "/    \\", "(______)", "(________)", "/________\\"};
    if (row >= 1 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 1] : BLACK[row - 1], light);
    return blnkRow(light);
}

char *Queen::drawPce(const size_t cellRow) const {
    return drwQuen(this->loc.cellClr(), cellRow, this->pceClr);
}

Array Queen::getMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    Array mves{this->lineMov(board, tgtMode, intrpse, player)};
    mves.push_back(this->diagMov(board, tgtMode, intrpse, player));
    return mves;
}
