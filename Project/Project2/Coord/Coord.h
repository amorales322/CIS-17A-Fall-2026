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
#include <climits>  // C Numeric Limits Library
#include <cctype>   // Character Handling Library
using namespace std;

#include "../Piece/PieceID.h"
#include "../Player/Player.h"

class Coord {
private:
    char row;
    char col;

    // File writer/reader utility functions
    char *recast(Coord &data) { return reinterpret_cast<char *>(&data); }

    void read(fstream &file) { file.read(recast(*this), sizeof(*this)); }

    void write(fstream &file) { file.write(recast(*this), sizeof(*this)); }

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

    bool cellClr() const { return (this->col + this->row - 1) % 2 != 0; }
    static bool cellClr(const size_t row, const size_t col) { return (col + row - 1) % 2 != 0; }

    /*
     * Setters
     */
    void setRow(char newRow) { this->row = newRow; }
    void setCol(char newCol) { this->col = newCol; }

    /*
     * Utility Functions
     */
    bool isOOB() const { return this->row < 1 || this->row > 8 || this->col < 1 || this->col > 8; }

    /*
     * Path Calcuation Functions
     */
    Coord walkPth(char, char);


    /*
     * Operator Overloads
     */
    // File Stream Insertion/Extraction Operator Overloads
    friend fstream &operator<<(fstream &, Coord &);

    friend fstream &operator>>(fstream &, Coord &);

    // Stream Insertion/Extraction Operator Overloads
    friend ostream &operator<<(ostream &, const Coord &);
    friend ostream &operator<<(ostream &out, const Coord *coord);

    friend istream &operator>>(istream &, Coord &);

    // Arithmetic Operator Overloads
    friend Coord operator+(const Coord &a, const Coord &b) { return {static_cast<char>(a.row + b.row), static_cast<char>(a.col + b.col)}; }
    void operator+=(const Coord &);

    // Assignment Operator Overloads
    Coord &operator=(const Coord &) = default;

    // Comparison Operaetor Overloads
    friend bool operator<=(const Coord &a, const Coord &b) { return a.row <= b.row && a.col <= b.col; }
    friend bool operator==(const Coord &a, const Coord &b) { return a.row == b.row && a.col == b.col; }
    friend bool operator==(const Coord *a, const Coord &b) { return *a == b; }
    friend bool operator!=(const Coord &a, const Coord &b) { return !(a == b); }
};


#endif
