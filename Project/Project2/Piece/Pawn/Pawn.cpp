/*
 * File: Pawn.cpp
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Pawn Class Implementation
 */

#include "Pawn.h"

static char *drwPawn(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_", "(#)", "(###)", "_|#|_", "(#####)", "/#####\\"};
    static const char *BLACK[]{"_", "(_)", "(___)", "_|_|_", "(_____)", "/_____\\"};
    if (row >= 6 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 6] : BLACK[row - 6], light);
    return blnkRow(light);
}

char *Pawn::drawPce(const size_t cellRow) {
    return drwPawn(this->getLoc().cellClr(), cellRow, this->pceClr);
}
