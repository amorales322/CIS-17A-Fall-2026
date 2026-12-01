/*
 * File: Screen.h
 * Author: Anthony Morales
 * Created on December 1, 2026, 11:18 AM
 * Purpose: Screen Class Implementation
 */

#include "Screen.h"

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
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << '|' << getBlnk(lftWdth, lghtCel) << ' ' << content << ' ' << getBlnk(rgtWdth, lghtCel);
}

void Screen::drawNum(const char *content, const size_t width) {
    size_t remWdth{width - strlen(content) - 1};
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << getBlnk(lftWdth, false) << ' ' << content << ' ' << getBlnk(rgtWdth, false);
}

void Screen::drClmRw(const char *left, const char *right, const size_t inrWdth, const bool lghtCel, const char filChar) {
    static const size_t width{23};
    size_t remWdth{width - inrWdth - strlen(left) - strlen(right) - 2};
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << '|' << getBlnk(lftWdth, lghtCel) << ' ' << left << getBlnk(inrWdth, filChar) << right << ' ' << getBlnk(rgtWdth, lghtCel);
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
    if (row >= 3 && row <= 7)
        drawNum(letter[row - 3]);
    else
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

void Screen::drawBrd() {
    Piece *curPce;
    bool lghtCel;

    // Draw Board Numbers
    cout << "\n\n" << this->brdRef->black->getName() << "\n\n";
    for (size_t cellRow{3}; cellRow < 9; cellRow++) {
        for (size_t col{0}; col < this->brdRef->getHrSz() - 1; col++) {
            switch (col) {
                case 1:
                    drawA(cellRow);
                    break;
                case 2:
                    drawB(cellRow);
                    break;
                case 3:
                    drawC(cellRow);
                    break;
                case 4:
                    drawD(cellRow);
                    break;
                case 5:
                    drawE(cellRow);
                    break;
                case 6:
                    drawF(cellRow);
                    break;
                case 7:
                    drawG(cellRow);
                    break;
                case 8:
                    drawH(cellRow);
                    break;
                default:
                    cout << getBlnk(24, false);
            }
        }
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
                        curPce->drawPce(lghtCel, cellRow);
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
    cout << "+\n\n" << this->brdRef->white->getName() << "\n\n";
}
