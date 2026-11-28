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
    char r;
    char c;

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

    char row() const { return this->r; }

    char col() const { return this->c; }

    void setRow(char newRow) { this->r = newRow; }

    void setCol(char newCol) { this->c = newCol; }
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


    friend Coord operator+(const Coord &a, const Coord &b) {
        return {static_cast<char>(a.r + b.r), static_cast<char>(a.c + b.c)};
    }

    void operator+=(const Coord &);

    void operator=(const Coord &);

    friend bool operator<=(const Coord &a, const Coord &b) { return a.r <= b.r && a.c <= b.c; }

    friend bool operator==(const Coord &a, const Coord &b) { return a.r == b.r && a.c == b.c; }

    friend bool operator!=(const Coord &a, const Coord &b) { return !(a == b); }
};


#endif
