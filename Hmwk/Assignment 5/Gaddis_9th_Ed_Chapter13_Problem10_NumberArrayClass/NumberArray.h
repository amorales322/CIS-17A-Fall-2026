/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:41 PM
 * Purpose:  Number Array Class Header File
 */

#ifndef NUMBERARRAY_H
#define NUMBERARRAY_H

#include <cstddef> // C Standard Definitions Library
using namespace std;

class NumberArray {
private:
    float *data;
    size_t size;
    size_t utilSze;

    float *alloc(const size_t s) {
        return new float[s];
    }

    void filRand(int, int = 0);

public:
    NumberArray(size_t, bool = false);

    float &operator[](const size_t i) {
        return this->data[i];
    }

    float getMax() const;

    float getMin() const;

    float getAvg() const;

    size_t getSize() const {
        return this->utilSze;
    }

    size_t getCap() const {
        return this->size;
    }

    void print() const;

    ~NumberArray();
};


#endif
