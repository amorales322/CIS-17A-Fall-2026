/*
 * File: Array.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 6:16 PM
 * Purpose: Array Class Header File
 */

#ifndef ARRAY_H
#define ARRAY_H

#include "../Coord/Coord.h"

#include <iostream> // Input Output Library
using namespace std;

class Array {
private:
    Coord **data;
    unsigned int capcty;
    unsigned int sze;

    static const size_t DEFSIZE = 15;

    // Memory Allocator/Deallocator/Copy/Resize
    static Coord **alloc(size_t);

    static void dealloc(Coord **, size_t);

    static Coord **copy(const Coord *const*, size_t);

    void resize(size_t);

public:
    /*
     * Constructors
     */
    Array();

    Array(size_t);

    Array(const Array *);

    /*
     * Getters
     */
    bool empty() const { return this->sze == 0; }

    size_t size() const { return this->sze; }

    size_t capcity() const { return this->capcty; }

    /*
     * Operator Overloads
     */
    Coord *operator[](size_t) const;

    Array &operator=(const Array *);

    friend ostream &operator<<(ostream &, const Array *);

    /*
     * Array Modifiers
     */
    void push_back(const Coord *);

    void push_back(const Coord &);

    void push_back(const Array *);

    void remove(int = -1);

    void clear();

    /*
     * Miscellaneous
     */
    int search(const Coord &) const;

    /*
     * Destructor
     */
    ~Array();
};

#endif
