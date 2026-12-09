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

Array Pawn::getMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    return this->pawnMov(board, tgtMode, intrpse, player);
}

char *Pawn::drawPce(const size_t cellRow) const {
    return drwPawn(this->loc.cellClr(), cellRow, this->pceClr);
}
