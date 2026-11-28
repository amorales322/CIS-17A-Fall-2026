/*
 * File: Coord.cpp
 * Author: Anthony Morales
 * Created on November 21, 2026, 11:40 AM
 * Purpose: Coord Class Implementation
 */

#include <fstream>  // File Handling Library
#include <iostream> // Input Output Library
#include <climits>  // C Numeric Limits Library
using namespace std;

#include "Coord.h"

/*
 * Constructors
 */

Coord::Coord() : r{CHAR_MIN}, c{CHAR_MIN} {}

Coord::Coord(const char row, const char col) : r{row}, c{col} {}

Coord::Coord(const Coord &toCopy) : r{toCopy.r}, c{toCopy.c} {}

Coord::Coord(const Coord *const toCopy) : r{toCopy->r}, c{toCopy->c} {}

/*
 * Operator Overloads
 */
fstream &operator<<(fstream &file, Coord *const coord) {
    file.write(reinterpret_cast<char *>(coord), sizeof(Coord));
    return file;
}

fstream &operator>>(fstream &file, Coord *const coord) {
    file.read(reinterpret_cast<char *>(coord), sizeof(Coord));
    return file;
}

ostream &operator<<(ostream &out, const Coord *const coord) {
    out << static_cast<char>(coord->c + 64) << static_cast<char>(coord->r + 48);
    return out;
}

istream &operator>>(istream &in, Coord *const coord) {
    string input{};
    in >> input;

    if (input == "-1") {
        coord->r = -1;
        coord->c = -1;
        return in;
    }
    if (input == "-2") {
        coord->r = -2;
        coord->c = -2;
        return in;
    }
    if (input.length() == 2 && toupper(input[0]) <= 'H' && toupper(input[0]) >= 'A' && input[1] <= '8' && input[1] >= '1') {
        coord->r = input[1] - 48;
        coord->c = toupper(input[0]) - 64;
        return in;
    }

    cout << "Invalid board coordinate. Enter new board coordinate: ";
    return in >> coord;
}

void Coord::operator+=(const Coord &coord) {
    this->r += coord.r;
    this->c += coord.c;
}

void Coord::operator=(const Coord &coord) {
    this->r = coord.r;
    this->c = coord.c;
}
