/*
 * File: Bishop.cpp
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Bishop Class Implementation
 */

#include "Bishop.h"

static char *drwBshp(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_O", "/#//\\ ", "{#####}", "\\___/", "(###)", "|#|", "/###\\", "(#####)", "(#######)", "/#######\\"};
    static const char *BLACK[]{"_O", "/ //\\ ", "{_____}", "\\___/", "(___)", "| |", "/   \\", "(_____)", "(_______)", "/_______\\"};
    if (row >= 2 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 2] : BLACK[row - 2], light);
    return blnkRow(light);
}

Array Bishop::getMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    return this->diagMov(board, tgtMode, intrpse, player);
}

char *Bishop::drawPce(const size_t cellRow) const {
    return drwBshp(this->loc.cellClr(), cellRow, this->pceClr);
}
