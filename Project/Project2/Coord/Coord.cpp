/*
 * File: Coord.cpp
 * Author: Anthony Morales
 * Created on November 21, 2026, 11:40 AM
 * Purpose: Coord Class Implementation
 */

#include "Coord.h"

#include <cctype>   // C Character Handling Library
using namespace std;

/*
 * Operator Overloads
 */
fstream &operator<<(fstream &file, Coord &coord) {
    coord.write(file);
    return file;
}

fstream &operator>>(fstream &file, Coord &coord) {
    coord.read(file);
    return file;
}

ostream &operator<<(ostream &out, const Coord &coord) {
    out << static_cast<char>(coord.col + 64) << static_cast<char>(coord.row + 48);
    return out;
}

ostream &operator<<(ostream &out, const Coord *coord) {
    out << static_cast<char>(coord->col + 64) << static_cast<char>(coord->row + 48);
    return out;
}

istream &operator>>(istream &in, Coord &coord) {
    string input{};
    in >> input;

    if (input == "-1") {
        coord.setRow(-1);
        coord.setCol(-1);
        return in;
    }
    if (input == "-2") {
        coord.setRow(-2);
        coord.setCol(-2);
        return in;
    }
    if (input.length() == 2 && toupper(input[0]) <= 'H' && toupper(input[0]) >= 'A' && input[1] <= '8' && input[1] >= '1') {
        coord.setRow(static_cast<char>(input[1] - 48));
        coord.setCol(static_cast<char>(toupper(input[0]) - 64));
        return in;
    }

    cout << "Invalid board coordinate. Enter new board coordinate: ";
    return in >> coord;
}

void Coord::operator+=(const Coord &coord) {
    this->row += coord.row;
    this->col += coord.col;
}
