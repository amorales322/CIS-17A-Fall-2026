/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Implementation
 */

#include "Screen.h"

Screen *Screen::scrnIns = nullptr;

size_t Screen::clcLftW(const size_t width) {
    return width % 2 == 0 ? width / 2 : width / 2 + 1;
}

size_t Screen::clcRgtW(const size_t width) {
    return width / 2;
}

string Screen::getBlnk(const size_t width, const bool ligtCel) {
    return string(width, ligtCel ? '#' : ' ');
}

string Screen::getBlnk(const size_t width, const char fillChr) {
    return string(width, fillChr);
}

void Screen::drwBlRw(const bool lghtCel) {
    cout << '|' << getBlnk(23, lghtCel);
}

void Screen::drClmRw(const char *content, const bool lghtCel) {
    static const size_t width{23};
    size_t remWdth{width - strlen(content) - 2};

    // Print cell row
    cout << '|' << getBlnk(clcLftW(remWdth), lghtCel) << ' ' << content << ' ' << getBlnk(clcRgtW(remWdth), lghtCel);
}

void Screen::drClmRw(const char *left, const char *right, const size_t inrWdth, const bool lghtCel, const char filChar) {
    static const size_t width{23};
    size_t remWdth{width - inrWdth - strlen(left) - strlen(right) - 2};

    // Print cell row
    cout << '|' << getBlnk(clcLftW(remWdth), lghtCel) << ' ' << left << getBlnk(inrWdth, filChar) << right << ' ' << getBlnk(clcRgtW(remWdth), lghtCel);
}

void Screen::drClmRw(const char *left, const char *right, const size_t inrWdth, const bool lghtCel, const PlyrClr &player, const char filChar) {
    if (player == PlyrClr::WHITE)
        drClmRw(left, right, inrWdth, lghtCel, '#');
    else {
        if (filChar == '\0')
            drClmRw(left, right, inrWdth, lghtCel, ' ');
        else
            drClmRw(left, right, inrWdth, lghtCel, filChar);
    }
}

void Screen::drASCII(const char *letter[], const size_t row) {
    if (row >= 3 && row <= 7) {
        size_t remWdth{23 - strlen(letter[row - 3]) - 1};
        // Print cell row
        cout << getBlnk(clcLftW(remWdth), false) << ' ' << letter[row - 3] << ' ' << getBlnk(clcRgtW(remWdth), false);
    } else
        cout << getBlnk(24, false);
}

/*
 * Letters
 * https://www.asciiart.eu/text-to-ascii-art
 */

void Screen::drawA(const size_t row) {
    static const char *LETTER[] = {"_", "/ \\", "/ _ \\", "/ ___ \\", "/_/   \\_\\"};
    drASCII(LETTER, row);
}

void Screen::drawB(const size_t row) {
    static const char *LETTER[] = {"____", "| __ )", "|  _ \\", "| |_) |", "|____/"};
    drASCII(LETTER, row);
}

void Screen::drawC(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |     ", "| |___  ", "\\____|"};
    drASCII(LETTER, row);
}

void Screen::drawD(const size_t row) {
    static const char *LETTER[] = {"____", "|  _ \\", "| | | |", "| |_| |", "|____/"};
    drASCII(LETTER, row);
}

void Screen::drawE(const size_t row) {
    static const char *LETTER[] = {"_____", "| ____|", "|  _| ", "| |___", "|_____|"};
    drASCII(LETTER, row);
}

void Screen::drawF(const size_t row) {
    static const char *LETTER[] = {"_____", "|  ___|", "| |_  ", "|  _| ", "|_|   "};
    drASCII(LETTER, row);
}

void Screen::drawG(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |  _  ", "| |_| |  ", "\\____|"};
    drASCII(LETTER, row);
}

void Screen::drawH(const size_t row) {
    static const char *LETTER[] = {"_   _", "| | | |", "| |_| |", "|  _  |", "|_| |_|"};
    drASCII(LETTER, row);
}

/*
 * Numbers
 */
void Screen::draw1(const size_t row) {
    static const char *NUMBER[] = {" _ ", "/ |", "| |", "| |", "|_|"};
    drASCII(NUMBER, row);
}

void Screen::draw2(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "|___ \\ ", "  __) |", " / __/ ", "|_____|"};
    drASCII(NUMBER, row);
}

void Screen::draw3(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___ / ", "  |_ \\ ", " ___) |", "|____/ "};
    drASCII(NUMBER, row);
}

void Screen::draw4(const size_t row) {
    static const char *NUMBER[] = {" _  _   ", "| || |  ", "| || |_ ", "|__   _|", "   |_|  "};
    drASCII(NUMBER, row);
}

void Screen::draw5(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "| ___| ", "|___ \\ ", " ___) |", "|____/ "};
    drASCII(NUMBER, row);
}

void Screen::draw6(const size_t row) {
    static const char *NUMBER[] = {"  __   ", " / /_  ", "| '_ \\ ", "| (_) |", " \\___/ "};
    drASCII(NUMBER, row);
}

void Screen::draw7(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___  |", "   / / ", "  / /  ", " /_/   "};
    drASCII(NUMBER, row);
}

void Screen::draw8(const size_t row) {
    static const char *NUMBER[] = {"  ___  ", " ( _ ) ", " / _ \\ ", "| (_) |", " \\___/ "};
    drASCII(NUMBER, row);
}

void Screen::draw9(const size_t row) {
    static const char *NUMBER[] = {"  ___  ", " / _ \\ ", "| (_) |", " \\__, |", "   /_/ "};
    drASCII(NUMBER, row);
}

/*
 * Alphanumeric draw function
 */
void Screen::drwAlNm(const char num, const size_t row) {
    switch (num) {
        case '1':
            draw1(row);
            break;
        case '2':
            draw2(row);
            break;
        case '3':
            draw3(row);
            break;
        case '4':
            draw4(row);
            break;
        case '5':
            draw5(row);
            break;
        case '6':
            draw6(row);
            break;
        case '7':
            draw7(row);
            break;
        case '8':
            draw8(row);
            break;
        case '9':
            draw9(row);
        default:
            cout << getBlnk(24, false);
    }
}

/*
 * Piece Drawing Functions
 */
void Screen::drwKing(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 0:
            drClmRw(".::.", light);
            break;
        case 1:
            drClmRw("_::_", light);
            break;
        case 2:
            drClmRw("/", "\\", 4, light, '_');
            break;
        case 3:
            drClmRw("\\", "/", 6, light, player);
            break;
        case 4:
            drClmRw("\\", "/", 4, light, player, '_');
            break;
        case 5:
            drClmRw("(", ")", 4, light, '_');
            break;
        case 6:
            drClmRw("|", "|", 2, light, player);
            break;
        case 7:
            drClmRw("(", ")", 2, light, player, '_');
            break;
        case 8:
            drClmRw("/", "\\", 4, light, player);
            break;
        case 9:
            drClmRw("(", ")", 6, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 8, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drwQuen(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 1:
            drClmRw("_()_", light);
            break;
        case 2:
            drClmRw("_/____\\_", light);
            break;
        case 3:
            drClmRw("\\", "/", 6, light, player);
            break;
        case 4:
            drClmRw("\\", "/", 4, light, player, '_');
            break;
        case 5:
            drClmRw("(", ")", 4, light, '_');
            break;
        case 6:
            drClmRw("|", "|", 2, light, player);
            break;
        case 7:
            drClmRw("(", ")", 2, light, player, '_');
            break;
        case 8:
            drClmRw("/", "\\", 4, light, player);
            break;
        case 9:
            drClmRw("(", ")", 6, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 6, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drwRook(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 3:
            drClmRw("_  _  _", light);
            break;
        case 4:
            drClmRw(player == PlyrClr::WHITE ? "|#||#||#|" : "| || || |", light);
            break;
        case 5:
            drClmRw("|", "|", 7, light, player, '_');
            break;
        case 6:
            drClmRw(player == PlyrClr::WHITE ? "\\## " : "\\__ ", " /", 3, light, player, '_');
            break;
        case 7:
        case 9:
            drClmRw("|", player == PlyrClr::WHITE ? "|#|" : "| |", 3, light, player, '_');
            break;
        case 8:
            drClmRw(player == PlyrClr::WHITE ? "|#|" : "| |", "|", 3, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 7, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 7, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drwBshp(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 2:
            drClmRw("_O", light);
            break;
        case 3:
            drClmRw("/", "//\\", 1, light, player);
            break;
        case 4:
            drClmRw("{", "}", 5, light, player, '_');
            break;
        case 5:
            drClmRw("\\", "/", 3, light, '_');
            break;
        case 6:
            drClmRw("(", ")", 3, light, player, '_');
            break;
        case 7:
            drClmRw("|", "|", 1, light, player);
            break;
        case 8:
            drClmRw("/", "\\", 3, light, player);
            break;
        case 9:
            drClmRw("(", ")", 5, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 7, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 7, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drwKnit(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 3:
            drClmRw("^^__", light);
            break;
        case 4:
            drClmRw(" /", " _ \\_", 1, light, player);
            break;
        case 5:
            drClmRw("<|", "__<", 4, light, player);
            break;
        case 6:
            drClmRw("<|", "\\  ", 4, light, player);
            break;
        case 7:
            drClmRw("<|", "\\ ", 5, light, player);
            break;
        case 8:
            drClmRw("<|", "\\ ", 6, light, player);
            break;
        case 9:
            drClmRw("_|", "|_", 4, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 8, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 8, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drwPawn(const bool light, const size_t row, const PlyrClr &player) {
    switch (row) {
        case 6:
            drClmRw("_", light);
            break;
        case 7:
            drClmRw("(", ")", 1, light, player, '_');
            break;
        case 8:
            drClmRw("(", ")", 3, light, player, '_');
            break;
        case 9:
            drClmRw("_|", "|_", 1, light, player, '_');
            break;
        case 10:
            drClmRw("(", ")", 5, light, player, '_');
            break;
        case 11:
            drClmRw("/", "\\", 5, light, player, '_');
            break;
        default:
            drwBlRw(light);
    }
}

void Screen::drawPce(const Piece *piece, const bool lghtCel, const size_t cellRow) {
    PlyrClr whoPce{piece->whosPce()};
    switch (piece->pceType()) {
        case PieceID::KING:
            this->drwKing(lghtCel, cellRow, whoPce);
            break;
        case PieceID::QUEEN:
            this->drwQuen(lghtCel, cellRow, whoPce);
            break;
        case PieceID::ROOK:
            this->drwRook(lghtCel, cellRow, whoPce);
            break;
        case PieceID::BISHOP:
            this->drwBshp(lghtCel, cellRow, whoPce);
            break;
        case PieceID::KNIGHT:
            this->drwKnit(lghtCel, cellRow, whoPce);
            break;
        case PieceID::PAWN:
            this->drwPawn(lghtCel, cellRow, whoPce);
            break;
        default:
            drwBlRw(lghtCel);
    }
}

void Screen::drawBrd() {
    Piece *curPce;
    bool lghtCel;

    // Draw Board Numbers
    cout << "\n\n" << this->brdRef->getPlyr(PlyrClr::BLACK)->getName() << "\n\n";
    for (size_t cellRow{3}; cellRow < 9; cellRow++) {
        for (size_t col{0}; col < this->brdRef->getHrSz() - 1; col++)
            drwAlNm(static_cast<char>(col + 48), cellRow);

        cout << '\n';
    }

    for (size_t row{1}; row < this->brdRef->getVtSz() - 1; row++) {
        // Draw top of cell
        cout << getBlnk(24, false);
        for (size_t col{1}; col < this->brdRef->getHrSz() - 1; col++)
            cout << '+' << string(23, '-');
        cout << "+\n";
        for (size_t cellRow{0}; cellRow < 11; cellRow++) {
            for (size_t col{0}; col < this->brdRef->getHrSz() - 1; col++) {
                if (col == 0) {
                    switch (row) {
                        case 1:
                            draw1(cellRow);
                            break;
                        case 2:
                            draw2(cellRow);
                            break;
                        case 3:
                            draw3(cellRow);
                            break;
                        case 4:
                            draw4(cellRow);
                            break;
                        case 5:
                            draw5(cellRow);
                            break;
                        case 6:
                            draw6(cellRow);
                            break;
                        case 7:
                            draw7(cellRow);
                            break;
                        case 8:
                            draw8(cellRow);
                            break;
                        default:
                            cout << getBlnk(24, false);
                    }
                } else {
                    curPce = this->brdRef->getPce(row, col);
                    lghtCel = (col + row - 1) % 2 != 0;
                    if (!curPce->isEmpty())
                        this->drawPce(curPce, lghtCel, cellRow);
                    else
                        drwBlRw(lghtCel);
                }
            }
            cout << "|\n";
        }
    }
    // Draw bottom of board
    cout << getBlnk(24, false);
    for (size_t col{1}; col < this->brdRef->getHrSz() - 1; col++)
        cout << '+' << string(23, '-');
    cout << "+\n\n" << this->brdRef->getPlyr(PlyrClr::WHITE)->getName() << "\n\n";
}
