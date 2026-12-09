/*
 * File: Knight.cpp
 * Author: Anthony Morales
 * Created on December 6, 2026, 4:20 PM
 * Purpose: Knight Class Implementation
 */

#include "Knight.h"

static char *drwKnit(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"^^__", " /# _ \\_", "<|####__<", "<|####\\  ", "<|#####\\ ", "<|######\\ ", "_|####|_", "(########)", "/########\\"};
    static const char *BLACK[]{"^^__", " /  _ \\_", "<|    __<", "<|    \\  ", "<|     \\ ", "<|      \\ ", "_|    |_", "(________)", "/________\\"};
    if (row >= 3 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 3] : BLACK[row - 3], light);
    return blnkRow(light);
}

Array Knight::getMves(const Board *const board, const bool tgtMode, const bool intrpse, const PlyrClr player) const {
    return this->knitMov(board, tgtMode, intrpse, player);
}

char *Knight::drawPce(const size_t cellRow) const {
    return drwKnit(this->loc.cellClr(), cellRow, this->pceClr);
}
