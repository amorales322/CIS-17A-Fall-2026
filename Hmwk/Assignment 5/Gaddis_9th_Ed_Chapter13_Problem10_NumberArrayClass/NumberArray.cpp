/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 9:41 PM
 * Purpose:  Number Array Class Implementation
 */

#include <cstdlib>  // C Standard Library
#include <iostream> // Input Output Library
#include <iomanip>  // Output Formatting Library
using namespace std;

#include "NumberArray.h"

void NumberArray::filRand(const int max, const int min) {
    if (this->size != 0)
        for (size_t i{0}; i < this->size; i++)
            this->data[i] = (rand() % (max - min + 1) + min) + (static_cast<float>(rand()) / static_cast<float>(RAND_MAX));

    this->utilSze = this->size;
}

NumberArray::NumberArray(const size_t size, const bool fill) {
    this->data = alloc(size);
    this->size = size;

    if (fill)
        filRand(99);
}

float NumberArray::getMax() const {
    float max = this->data[0];
    for (size_t i{1}; i < this->utilSze; i++)
        if (this->data[i] > max)
            max = this->data[i];

    return max;
}

float NumberArray::getMin() const {
    float min = this->data[0];
    for (size_t i{1}; i < this->utilSze; i++)
        if (this->data[i] < min)
            min = this->data[i];

    return min;
}

float NumberArray::getAvg() const {
    float avg{0.0f};
    for (size_t i{0}; i < this->utilSze; i++)
        avg += this->data[i];

    return avg / this->utilSze;
}

NumberArray::~NumberArray() {
    delete []this->data;
    this->data = nullptr;
}

void NumberArray::print() const {
    cout << fixed << setprecision(5);
    for (size_t i{0}; i < this->utilSze; i++)
        cout << this->data[i] << (i < this->utilSze - 1 ? ", " : "");
    cout << '\n';
}
