/*
 * File: ASCII.h
 * Author: Anthony Morales
 * Created on December 3, 2026, 12:51 PM
 * Purpose: Alphnumeric Text Printing Function Implementations
 */

#include "ASCII.h"

/*
 * Utility Functions
 */
size_t clcLftW(const size_t width) {
    return width % 2 == 0 ? width / 2 : width / 2 + 1;
}

size_t clcRgtW(const size_t width) {
    return width / 2;
}

char *empSpce(const size_t w, const bool lghtCel) {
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

char *columRw(const char *content, const bool lghtCel, const bool border) {
    static const unsigned char width{25};
    static char buffer[width];

    size_t contWth{strlen(content)};
    size_t remWdth{width - contWth - 2};
    size_t lftWdth{clcLftW(remWdth)};

    buffer[0] = border ? '|' : ' ';
    // https://en.cppreference.com/cpp/string/byte/memset
    memset(buffer + 1, lghtCel ? '#' : ' ', width - 2);
    // https://en.cppreference.com/cpp/string/byte/memcpy
    memcpy(buffer + 1 + lftWdth, content, contWth);

    buffer[lftWdth] = ' ';
    buffer[lftWdth + contWth + 1] = ' ';

    // Print cell row
    return buffer;
}

char *drASCII(const char *letter[], const size_t row) {
    if (row >= 3 && row <= 7)
        return columRw(letter[row - 3], false, false);
    return empSpce(24, false);
}

/*
 * Letters
 * https://www.asciiart.eu/text-to-ascii-art
 */

char *drawA(const size_t row) {
    static const char *LETTER[] = {"_", "/ \\", "/ _ \\", "/ ___ \\", "/_/   \\_\\"};
    return drASCII(LETTER, row);
}

char *drawB(const size_t row) {
    static const char *LETTER[] = {"____", "| __ )", "|  _ \\", " | |_) |", "|____/"};
    return drASCII(LETTER, row);
}

char *drawC(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |     ", "| |___  ", "\\____|"};
    return drASCII(LETTER, row);
}

char *drawD(const size_t row) {
    static const char *LETTER[] = {"____", "|  _ \\", " | | | |", " | |_| |", "|____/"};
    return drASCII(LETTER, row);
}

char *drawE(const size_t row) {
    static const char *LETTER[] = {"_____", "| ____|", "|  _|  ", "| |___ ", "|_____|"};
    return drASCII(LETTER, row);
}

char *drawF(const size_t row) {
    static const char *LETTER[] = {" _____", " |  ___|", "| |_  ", "|  _| ", "|_|   "};
    return drASCII(LETTER, row);
}

char *drawG(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |  _  ", " | |_| |  ", "\\____|"};
    return drASCII(LETTER, row);
}

char *drawH(const size_t row) {
    static const char *LETTER[] = {"_   _", "| | | |", "| |_| |", "|  _  | ", "|_| |_|"};
    return drASCII(LETTER, row);
}

/*
 * Numbers
 */
char *draw1(const size_t row) {
    static const char *NUMBER[] = {" _ ", "/ |", "| |", "| |", "|_|"};
    return drASCII(NUMBER, row);
}

char *draw2(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "|___ \\ ", "  __) |", " / __/ ", "|_____|"};
    return drASCII(NUMBER, row);
}

char *draw3(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___ / ", "  |_ \\ ", " ___) |", "|____/ "};
    return drASCII(NUMBER, row);
}

char *draw4(const size_t row) {
    static const char *NUMBER[] = {" _  _   ", "| || |  ", "| || |_ ", "|__   _|", "   |_|  "};
    return drASCII(NUMBER, row);
}

char *draw5(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "| ___| ", "|___ \\ ", " ___) |", "|____/ "};
    return drASCII(NUMBER, row);
}

char *draw6(const size_t row) {
    static const char *NUMBER[] = {"  __   ", " / /_  ", "| '_ \\ ", "| (_) |", " \\___/ "};
    return drASCII(NUMBER, row);
}

char *draw7(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___  |", "   / / ", "  / /  ", " /_/   "};
    return drASCII(NUMBER, row);
}

char *draw8(const size_t row) {
    static const char *NUMBER[] = {"  ___  ", " ( _ ) ", " / _ \\ ", "| (_) |", " \\___/ "};
    return drASCII(NUMBER, row);
}

char *draw9(const size_t row) {
    static const char *NUMBER[] = {"  ___  ", " / _ \\ ", "| (_) |", " \\__, |", "   /_/ "};
    return drASCII(NUMBER, row);
}

/*
 * Main Draw Function
 */
char *drwAlNm(const char num, const size_t row) {
    switch (num) {
        case '1':
            return draw1(row);
        case '2':
            return draw2(row);
        case '3':
            return draw3(row);
        case '4':
            return draw4(row);
        case '5':
            return draw5(row);
        case '6':
            return draw6(row);
        case '7':
            return draw7(row);
        case '8':
            return draw8(row);
        case '9':
            return draw9(row);
        case 'A':
            return drawA(row);
        case 'B':
            return drawB(row);
        case 'C':
            return drawC(row);
        case 'D':
            return drawD(row);
        case 'E':
            return drawE(row);
        case 'F':
            return drawF(row);
        case 'G':
            return drawG(row);
        case 'H':
            return drawH(row);
        default:
            return empSpce(24, false);
    }
}
