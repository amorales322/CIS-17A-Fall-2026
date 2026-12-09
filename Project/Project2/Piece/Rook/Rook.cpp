/*
 * File: Rook.cpp
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Rook Class Implementation
 */

#include "Rook.h"

static char *drwRook(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_  _  _", "|#||#||#|", "|#######|", "\\## ### /", "|###|#|", "|#|###|", "|###|#|", "(#######)", "/#######\\"};
    static const char *BLACK[]{"_  _  _", "| || || |", "|_______|", "\\__ ___ /", "|___| |", "| |___|", "|___| |", "(_______)", "/_______\\"};
    if (row >= 3 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 3] : BLACK[row - 3], light);
    return blnkRow(light);
}

char *Rook::drawPce(const size_t cellRow) const {
    return drwRook(this->loc.cellClr(), cellRow, this->pceClr);
}

Array Rook::getMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    return this->lineMov(board, tgtMode, intrpse, player);
}
