/*
 * File: ASCII.h
 * Author: Anthony Morales
 * Created on December 3, 2026, 12:51 PM
 * Purpose: Alphnumeric Text Printing Function Implementations
 */

#include "ASCII.h"

#include <cctype>   // Character Handling Library
#include <cstring>  // C String Library
#include <iostream> // Input Output Library
using namespace std;

/*
 * Utility Functions
 */
static size_t clcLftW(const size_t width) {
    return width % 2 == 0 ? width / 2 : width / 2 + 1;
}

static char *empSpce(const size_t w, const bool lghtCel) {
    static const unsigned char width{25};
    static char buffer[width];

    // https://en.cppreference.com/cpp/string/byte/memset
    memset(buffer, lghtCel ? '#' : ' ', 25);
    buffer[w < 25 ? w : 24] = '\0';

    return buffer;
}

char *blnkRow(const bool lghtCel) {
    static const unsigned char width{25};
    static char buffer[width]{'|'};

    // https://en.cppreference.com/cpp/string/byte/memset
    memset(buffer + 1, lghtCel ? '#' : ' ', 23);
    buffer[25] = '\0';

    return buffer;
}

char *columRw(const char *content, const bool lghtCel, size_t w, const bool border) {
    static const unsigned char width{25};
    static char buffer[width];

    const size_t contWth{strlen(content)};

    if (w < contWth + 3)
        w = contWth + 3;

    const size_t remWdth{w - contWth - 1};
    const size_t lftWdth{clcLftW(remWdth)};

    buffer[0] = border ? '|' : ' ';
    // https://en.cppreference.com/cpp/string/byte/memset
    memset(buffer + 1, lghtCel ? '#' : ' ', w - 1);
    // https://en.cppreference.com/cpp/string/byte/memcpy
    memcpy(buffer + 1 + lftWdth, content, contWth);

    buffer[lftWdth] = ' ';
    buffer[lftWdth + contWth + 1] = ' ';
    buffer[w] = '\0';

    // Print cell row
    return buffer;
}

static char *drASCII(const char *letter[], const size_t row, const size_t width) {
    if (row >= 3 && row <= 7)
        return columRw(letter[row - 3], false, width, false);
    return empSpce(width, false);
}

/*
 * Letters
 * https://www.asciiart.eu/text-to-ascii-art
 */

static char *drawA(const size_t row, const size_t width) {
    static const char *LETTER[] = {"    _    ", "   / \\   ", "  / _ \\  ", " / ___ \\ ", "/_/   \\_\\"};
    return drASCII(LETTER, row, width);
}

static char *drawB(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ____  ", "| __ ) ", "|  _ \\ ", "| |_) |", "|____/ "};
    return drASCII(LETTER, row, width);
}

static char *drawC(const size_t row, const size_t width) {
    static const char *LETTER[] = {"  ____ ", " / ___|", "| |    ", "| |___ ", " \\____|"};
    return drASCII(LETTER, row, width);
}

static char *drawD(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ____  ", "|  _ \\ ", "| | | |", "| |_| |", "|____/ "};
    return drASCII(LETTER, row, width);
}

static char *drawE(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _____ ", "| ____|", "|  _|  ", "| |___ ", "|_____|"};
    return drASCII(LETTER, row, width);
}

static char *drawF(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _____ ", "|  ___|", "| |_   ", "|  _|  ", "|_|    "};
    return drASCII(LETTER, row, width);
}

static char *drawG(const size_t row, const size_t width) {
    static const char *LETTER[] = {"  ____ ", " / ___|", "| |  _ ", "| |_| |", " \\____|"};
    return drASCII(LETTER, row, width);
}

static char *drawH(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _   _ ", "| | | |", "| |_| |", "|  _  |", "|_| |_|"};
    return drASCII(LETTER, row, width);
}

static char *drawI(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ___ ", "|_ _|", " | | ", " | | ", "|___|"};
    return drASCII(LETTER, row, width);
}

static char *drawJ(const size_t row, const size_t width) {
    static const char *LETTER[] = {"     _ ", "    | |", " _  | |", "| |_| |", " \\___/ "};
    return drASCII(LETTER, row, width);
}

static char *drawK(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _  __", "| |/ /", "| ' / ", "| . \\ ", "|_|\\_\\"};
    return drASCII(LETTER, row, width);
}

static char *drawL(const size_t row, const size_t width) {
    static const char *LETTER[] = {"_      ", "| |    ", "| |    ", "| |___ ", "|_____|"};
    return drASCII(LETTER, row, width);
}

static char *drawM(const size_t row, const size_t width) {
    static const char *LETTER[] = {" __  __ ", "|  \\/  |", "| |\\/| |", "| |  | |", "|_|  |_|"};
    return drASCII(LETTER, row, width);
}

static char *drawN(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _   _ ", "| \\ | |", "|  \\| |", "| |\\  |", "|_| \\_|"};
    return drASCII(LETTER, row, width);
}

static char *drawO(const size_t row, const size_t width) {
    static const char *LETTER[] = {"  ___  ", " / _ \\ ", "| | | |", "| |_| |", " \\___/ "};
    return drASCII(LETTER, row, width);
}

static char *drawP(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ____  ", "|  _ \\ ", "| |_) |", "|  __/ ", "|_|    "};
    return drASCII(LETTER, row, width);
}

static char *drawQ(const size_t row, const size_t width) {
    static const char *LETTER[] = {"  ___  ", " / _ \\ ", "| | | |", "| |_| |", " \\__\\_\\"};
    return drASCII(LETTER, row, width);
}

static char *drawR(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ____  ", "|  _ \\ ", "| |_) |", "|  _ < ", "|_| \\_\\"};
    return drASCII(LETTER, row, width);
}

static char *drawS(const size_t row, const size_t width) {
    static const char *LETTER[] = {" ____  ", "/ ___| ", "\\___ \\ ", " ___) |", "|____/ "};
    return drASCII(LETTER, row, width);
}

static char *drawT(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _____ ", "|_   _|", "  | |  ", "  | |  ", "  |_|  "};
    return drASCII(LETTER, row, width);
}

static char *drawU(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _   _ ", "| | | |", "| | | |", "| |_| |", " \\___/ "};
    return drASCII(LETTER, row, width);
}

static char *drawV(const size_t row, const size_t width) {
    static const char *LETTER[] = {"__     __", "\\ \\   / /", " \\ \\ / / ", "  \\ V /  ", "   \\_/   "};
    return drASCII(LETTER, row, width);
}

static char *drawW(const size_t row, const size_t width) {
    static const char *LETTER[] = {"__        __", "\\ \\      / /", " \\ \\ /\\ / / ", "  \\ V  V /  ", "   \\_/\\_/   "};
    return drASCII(LETTER, row, width);
}

static char *drawX(const size_t row, const size_t width) {
    static const char *LETTER[] = {"__  __", "\\ \\/ /", " \\  / ", " /  \\ ", "/_/\\_\\"};
    return drASCII(LETTER, row, width);
}

static char *drawY(const size_t row, const size_t width) {
    static const char *LETTER[] = {"__   __", "\\ \\ / /", " \\ V / ", "  | |  ", "  |_|  "};
    return drASCII(LETTER, row, width);
}

static char *drawZ(const size_t row, const size_t width) {
    static const char *LETTER[] = {" _____", "|__  /", "  / /", "/ /_ ", "/____|"};
    return drASCII(LETTER, row, width);
}

/*
 * Numbers
 */
static char *draw1(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" _ ", "/ |", "| |", "| |", "|_|"};
    return drASCII(NUMBER, row, width);
}

static char *draw2(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" ____  ", "|___ \\ ", "  __) |", " / __/ ", "|_____|"};
    return drASCII(NUMBER, row, width);
}

static char *draw3(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" _____ ", "|___ / ", "  |_ \\ ", " ___) |", "|____/ "};
    return drASCII(NUMBER, row, width);
}

static char *draw4(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" _  _   ", "| || |  ", "| || |_ ", "|__   _|", "   |_|  "};
    return drASCII(NUMBER, row, width);
}

static char *draw5(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" ____  ", "| ___| ", "|___ \\ ", " ___) |", "|____/ "};
    return drASCII(NUMBER, row, width);
}

static char *draw6(const size_t row, const size_t width) {
    static const char *NUMBER[] = {"  __   ", " / /_  ", "| '_ \\ ", "| (_) |", " \\___/ "};
    return drASCII(NUMBER, row, width);
}

static char *draw7(const size_t row, const size_t width) {
    static const char *NUMBER[] = {" _____ ", "|___  |", "   / / ", "  / /  ", " /_/   "};
    return drASCII(NUMBER, row, width);
}

static char *draw8(const size_t row, const size_t width) {
    static const char *NUMBER[] = {"  ___  ", " ( _ ) ", " / _ \\ ", "| (_) |", " \\___/ "};
    return drASCII(NUMBER, row, width);
}

static char *draw9(const size_t row, const size_t width) {
    static const char *NUMBER[] = {"  ___  ", " / _ \\ ", "| (_) |", " \\__, |", "   /_/ "};
    return drASCII(NUMBER, row, width);
}

/*
 * Main Draw Function
 */
char *drwAlNm(const char num, const size_t row, const size_t width) {
    switch (num) {
        case '1':
            return draw1(row, width);
        case '2':
            return draw2(row, width);
        case '3':
            return draw3(row, width);
        case '4':
            return draw4(row, width);
        case '5':
            return draw5(row, width);
        case '6':
            return draw6(row, width);
        case '7':
            return draw7(row, width);
        case '8':
            return draw8(row, width);
        case '9':
            return draw9(row, width);
        case 'A':
            return drawA(row, width);
        case 'B':
            return drawB(row, width);
        case 'C':
            return drawC(row, width);
        case 'D':
            return drawD(row, width);
        case 'E':
            return drawE(row, width);
        case 'F':
            return drawF(row, width);
        case 'G':
            return drawG(row, width);
        case 'H':
            return drawH(row, width);
        case 'I':
            return drawI(row, width);
        case 'J':
            return drawJ(row, width);
        case 'K':
            return drawK(row, width);
        case 'L':
            return drawL(row, width);
        case 'M':
            return drawM(row, width);
        case 'N':
            return drawN(row, width);
        case 'O':
            return drawO(row, width);
        case 'P':
            return drawP(row, width);
        case 'Q':
            return drawQ(row, width);
        case 'R':
            return drawR(row, width);
        case 'S':
            return drawS(row, width);
        case 'T':
            return drawT(row, width);
        case 'U':
            return drawU(row, width);
        case 'V':
            return drawV(row, width);
        case 'W':
            return drawW(row, width);
        case 'X':
            return drawX(row, width);
        case 'Y':
            return drawY(row, width);
        case 'Z':
            return drawZ(row, width);

        default:
            return empSpce(width, false);
    }
}

void drwName(const char *name) {
    const size_t len{strlen(name)};

    for (size_t cRow{2}; cRow < 9; cRow++)
        for (size_t bCol{0}; bCol < len; bCol++)
            cout << drwAlNm(static_cast<char>(toupper(name[bCol])), cRow) << (bCol < len - 1 ? "" : "\n");
}
