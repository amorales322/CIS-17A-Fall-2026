/*
 * File: Coord.h
 * Author: Anthony Morales
 * Created on November 21, 2026, 11:40 AM
 * Purpose: Coord Class Header File
 */

#ifndef COORD_H
#define COORD_H

#include <fstream>  // File Handling Library
#include <iostream> // Input Output Library
using namespace std;

class Coord {
private:
    char row;
    char col;

public:
    /*
     * Constructors
     */
    Coord();

    Coord(char, char);

    Coord(const Coord *);

    Coord(const Coord &);

    /*
     * Getters
     */

    char getRow() const { return this->row; }

    char getCol() const { return this->col; }

    void setRow(char newRow) { this->row = newRow; }

    void setCol(char newCol) { this->col = newCol; }
    /*
     * Operator Overloads
     */

    // File Stream Input/Output
    friend fstream &operator<<(fstream &, Coord *);

    friend fstream &operator<<(fstream &file, Coord &coord) { return file << &coord; }

    friend fstream &operator>>(fstream &, Coord *);

    friend fstream &operator>>(fstream &file, Coord &coord) { return file >> &coord; }

    // Input/Output
    friend ostream &operator<<(ostream &, const Coord *);

    friend ostream &operator<<(ostream &out, const Coord &coord) { return out << &coord; }

    friend istream &operator>>(istream &, Coord *);

    friend istream &operator>>(istream &in, Coord &coord) { return in >> &coord; }

    // + operator
    friend Coord operator+(const Coord &a, const Coord &b) {
        return {static_cast<char>(a.row + b.row), static_cast<char>(a.col + b.col)};
    }

    // += Operator
    void operator+=(const Coord &);

    void operator=(const Coord &);

    friend bool operator<=(const Coord &a, const Coord &b) { return a.row <= b.row && a.col <= b.col; }

    friend bool operator==(const Coord &a, const Coord &b) { return a.row == b.row && a.col == b.col; }

    friend bool operator!=(const Coord &a, const Coord &b) { return !(a == b); }
};


#endif
