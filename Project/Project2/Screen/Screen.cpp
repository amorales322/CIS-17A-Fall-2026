/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Implementation
 */

#include "Screen.h"

Screen *Screen::scrnIns = nullptr;

/*
 * Piece Drawing Functions
 */
char *Screen::drwKing(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{".::.", "_::_", "_/____\\_", "\\######/", "\\####/", "(____)", "|##|", "(##)", "/####\\", "(######)", "(########)", "/________\\"};
    static const char *BLACK[]{".::.", "_::_", "_/____\\_", "\\      /", "\\____/", "(____)", "|  |", "(__)", "/    \\", "(______)", "(________)", "/________\\"};
    if (row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row] : BLACK[row], light);
    return blnkRow(light);
}

char *Screen::drwQuen(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_()_", "_/____\\_", "\\######/", "\\####/", "(____)", "|##|", "(##)", "/####\\", "(######)", "(########)", "/________\\"};
    static const char *BLACK[]{"_()_", "_/____\\_", "\\      /", "\\____/", "(____)", "|  |", "(__)", "/    \\", "(______)", "(________)", "/________\\"};
    if (row >= 1 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 1] : BLACK[row - 1], light);
    return blnkRow(light);
}

char *Screen::drwRook(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_  _  _", "|#||#||#|", "|#######|", "\\## ### /", "|###|#|", "|#|###|", "|###|#|", "(#######)", "/#######\\"};
    static const char *BLACK[]{"_  _  _", "| || || |", "|_______|", "\\__ ___ /", "|___| |", "| |___|", "|___| |", "(_______)", "/_______\\"};
    if (row >= 3 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 3] : BLACK[row - 3], light);
    return blnkRow(light);
}

char *Screen::drwBshp(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_O", "/#//\\ ", "{#####}", "\\___/", "(###)", "|#|", "/###\\", "(#####)", "(#######)", "/#######\\"};
    static const char *BLACK[]{"_O", "/ //\\ ", "{_____}", "\\___/", "(___)", "| |", "/   \\", "(_____)", "(_______)", "/_______\\"};
    if (row >= 2 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 2] : BLACK[row - 2], light);
    return blnkRow(light);
}

char *Screen::drwKnit(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"^^__", " /# _ \\_", "<|####__<", "<|####\\  ", "<|#####\\ ", "<|######\\ ", "_|####|_", "(########)", "/########\\"};
    static const char *BLACK[]{"^^__", " /  _ \\_", "<|    __<", "<|    \\  ", "<|     \\ ", "<|      \\ ", "_|    |_", "(________)", "/________\\"};
    if (row >= 3 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 3] : BLACK[row - 3], light);
    return blnkRow(light);
}

char *Screen::drwPawn(const bool light, const size_t row, const PlyrClr &player) {
    static const char *WHITE[]{"_", "(#)", "(###)", "_|#|_", "(#####)", "/#####\\"};
    static const char *BLACK[]{"_", "(_)", "(___)", "_|_|_", "(_____)", "/_____\\"};
    if (row >= 6 && row <= 11)
        return columRw(player == PlyrClr::WHITE ? WHITE[row - 6] : BLACK[row - 6], light);
    return blnkRow(light);
}

/*
 * Main Draw Functions
 */
char *Screen::drawPce(const size_t row, const size_t col, const size_t cellRow) {
    Piece *piece{this->brdRef->getPce(row, col)};
    PlyrClr whoPce{piece->whosPce()};
    bool lghtCel{(col + row - 1) % 2 != 0};

    switch (piece->pceType()) {
        case PieceID::KING:
            return this->drwKing(lghtCel, cellRow, whoPce);
        case PieceID::QUEEN:
            return this->drwQuen(lghtCel, cellRow, whoPce);
        case PieceID::ROOK:
            return this->drwRook(lghtCel, cellRow, whoPce);
        case PieceID::BISHOP:
            return this->drwBshp(lghtCel, cellRow, whoPce);
        case PieceID::KNIGHT:
            return this->drwKnit(lghtCel, cellRow, whoPce);
        case PieceID::PAWN:
            return this->drwPawn(lghtCel, cellRow, whoPce);
        default:
            return blnkRow(lghtCel);
    }
}

void Screen::drawBrd() {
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
            cout << drwAlNm(static_cast<char>(bRow + 48), cellRow , 24);
            // Draw cells
            for (size_t col{1}; col < Board::getHrSz() - 1; col++)
                cout << this->drawPce(bRow, col, cellRow) << (col < Board::getHrSz() - 2 ? "" : "|\n");
        }
    }
    // Draw bottom of board
    cout << celBrdr << "\n";
    drwName(this->brdRef->getPlyr(PlyrClr::WHITE)->getName());
    // Player 1 Name
}
