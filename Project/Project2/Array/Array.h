/*
 * File: Array.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 6:16 PM
 * Purpose: Array Class Header File
 */

#ifndef ARRAY_H
#define ARRAY_H

#include <iostream> // Input Output Library
using namespace std;

#include "../Coord/Coord.h"

class Array {
private:
    Coord **data;
    unsigned int capcty;
    unsigned int sze;

    static const size_t DEFSIZE = 15;

    // Utility Memory Allocator/Deallocator/Copy/Resize Functions
    static Coord **alloc(size_t);
    static void dealloc(Coord **, size_t);
    static Coord **newCopy(const Array &);
    void resize(size_t);

public:
    /*
     * Constructors
     */
    Array() : data{alloc(DEFSIZE)}, capcty{DEFSIZE}, sze{0} {}
    Array(size_t);
    Array(const Array *toCopy) : data{newCopy(*toCopy)}, capcty{toCopy->capcity()}, sze{toCopy->size()} {}

    /*
     * Getters
     */
    bool empty() const { return this->sze == 0; }

    unsigned int size() const { return this->sze; }

    unsigned int capcity() const { return this->capcty; }

    /*
     * Operator Overloads
     */
    Coord *operator[](size_t) const;

    Array &operator=(const Array *);

    Array &operator=(const Array &);

    friend ostream &operator<<(ostream &, const Array *);

    /*
     * Array Modifiers
     */
    void push_back(const Coord *);
    void push_back(const Coord &coord) { this->push_back(&coord); }
    void push_back(const Array *);
    void push_back(const Array &toApp) { this->push_back(&toApp); }

    void remove(size_t);

    void clear();

    /*
     * Element acessors
     */
    Coord *start() const { return this->data[0]; }
    Coord *end() const { return this->data[this->sze - 1]; }

    /*
     * Searching Function
     */
    int search(const Coord &) const;

    /*
     * Destructor
     */
    ~Array();
};

#endif
