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

Coord::Coord() {
    this->row = CHAR_MIN;
    this->col = CHAR_MIN;
}

Coord::Coord(const char row, const char col) {
    this->row = row;
    this->col = col;
}

Coord::Coord(const Coord &toCopy) {
    this->row = toCopy.row;
    this->col = toCopy.col;
}

Coord::Coord(const Coord *const toCopy) {
    this->row = toCopy->row;
    this->col = toCopy->col;
}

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
    out << static_cast<char>(coord->col + 64) << static_cast<char>(coord->row + 48);
    return out;
}

istream &operator>>(istream &in, Coord *const coord) {
    string input{};
    in >> input;

    if (input == "-1") {
        coord->row = -1;
        coord->col = -1;
        return in;
    }
    if (input == "-2") {
        coord->row = -2;
        coord->col = -2;
        return in;
    }
    if (input.length() == 2 && toupper(input[0]) <= 'H' && toupper(input[0]) >= 'A' && input[1] <= '8' && input[1] >= '1') {
        coord->row = input[1] - 48;
        coord->col = toupper(input[0]) - 64;
        return in;
    }

    cout << "Invalid board coordinate. Enter new board coordinate: ";
    return in >> coord;
}

void Coord::operator+=(const Coord &coord) {
    this->row += coord.row;
    this->col += coord.col;
}

void Coord::operator=(const Coord &coord) {
    this->row = coord.row;
    this->col = coord.col;
}
