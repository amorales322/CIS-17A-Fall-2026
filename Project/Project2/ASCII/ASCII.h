/*
 * File: ASCII.h
 * Author: Anthony Morales
 * Created on December 3, 2026, 12:51 PM
 * Purpose: Alphnumeric Text Printing Functions
 */

#ifndef ASCII_H
#define ASCII_H

#include <cstring>  // C String Library
#include <cctype>   // Character Handling Library
#include <iostream> // Input Output Library
using namespace std;

/*
 * Utility Functions
 */
char *blnkRow(bool);
char *columRw(const char *, bool, size_t = 24, bool = true);

/*
 * Main Draw Function
 */
char *drwAlNm(char, size_t, size_t = 0);

void drwName(const char *);

#endif //ASCII_H
