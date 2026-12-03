/*
 * File: ASCII.h
 * Author: Anthony Morales
 * Created on December 3, 2026, 12:51 PM
 * Purpose: Alphnumeric Text Printing Functions
 */

#ifndef ASCII_H
#define ASCII_H

#include <cstring>  // C String Library

/*
 * Utility Functions
 */
size_t clcLftW(size_t);
size_t clcRgtW(size_t);

char *empSpce(size_t, bool);
char *blnkRow(bool);
char *columRw(const char *, bool, bool = true);

char *drASCII(const char *[], size_t);

/*
 * Letters
 */
char *drawA(size_t);
char *drawB(size_t);
char *drawC(size_t);
char *drawD(size_t);
char *drawE(size_t);
char *drawF(size_t);
char *drawG(size_t);
char *drawH(size_t);

/*
 * Numbers
 */
char *draw1(size_t);
char *draw2(size_t);
char *draw3(size_t);
char *draw4(size_t);
char *draw5(size_t);
char *draw6(size_t);
char *draw7(size_t);
char *draw8(size_t);
char *draw9(size_t);

/*
 * Main Draw Function
 */
char *drwAlNm(char, size_t);

#endif //ASCII_H
