/*
 * File: Array.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 6:16 PM
 * Purpose: Array Class Implementation File
 */

#include "Array.h"
#include "../Coord/Coord.h"

/*
 * Private Memory Allocators/Deallocators/Copy/Resize
 */
Coord **Array::alloc(size_t s) {
    if (s < 2) {
        cout << "Invalid Array Size. Initializing with default size of " << DEFSIZE << ".\n";
        s = DEFSIZE;
    }

    // Todo: Memory Allocation Error
    Coord **newArry = new Coord *[s];
    for (size_t i{0}; i < s; i++)
        newArry[i] = nullptr;

    return newArry;
}

void Array::dealloc(Coord **array, const size_t s) {
    for (size_t i{0}; i < s; i++) {
        delete []array[i];
        array[i] = nullptr;
    }
    delete []array;
    array = nullptr;
}

Coord **Array::copy(const Coord *const *const toCopy, const size_t s) {
    Coord **copyRes = alloc(s);
    for (size_t i{0}; i < s; i++)
        copyRes[i] = new Coord(toCopy[i]);
    return copyRes;
}

void Array::resize(const size_t newSize) {
    Coord **newData = alloc(newSize);
    for (size_t i{0}; i < this->size(); i++)
        newData[i] = this->data[i];

    delete []this->data;
    this->data = newData;
    this->capcty = newSize;
}


/*
 * Constructors
 */
Array::Array() {
    this->data = alloc(DEFSIZE);
    this->capcty = DEFSIZE;
    this->sze = 0;
}

Array::Array(size_t s) {
    if (s < 2) {
        cout << "Invalid Array Size. Initializing with default size of " << DEFSIZE << ".\n";
        s = DEFSIZE;
    }
    this->data = alloc(s);
    this->capcty = s;
    this->sze = 0;
}

Array::Array(const Array *array) {
    this->data = copy(array->data, array->capcity());
    this->capcty = array->capcity();
    this->sze = array->size();
}


/*
 * Operator Overloads
 */
Coord *Array::operator[](const size_t i) const {
    // Todo: Implement Subscript Error
    return this->data[i];
}

Array &Array::operator=(const Array *toAssign) {
    dealloc(this->data, this->size());

    this->data = copy(toAssign->data, toAssign->capcity());
    this->capcty = toAssign->capcity();
    this->sze = toAssign->size();

    return *this;
}

ostream &operator<<(ostream &out, const Array *array) {
    if (!array->empty())
        for (size_t i{0}; i < array->size(); i++)
            out << array->data[i] << (i < array->size() - 1 ? " " : "");
    else
        out << "None";
    return out;
}

/*
 * Array Modifiers
 */
void Array::push_back(const Coord *const coord) {
    if (this->size() >= this->capcity())
        this->resize(this->capcity() + 1);
    this->data[this->sze++] = new Coord{coord};
}

void Array::push_back(const Coord &coord) {
    this->push_back(&coord);
}

void Array::push_back(const Array *const toApp) {
    if (!toApp->empty()) {
        size_t fnlSize{this->size() + toApp->size()};
        if (this->capcity() < fnlSize)
            resize(fnlSize);
        for (size_t i{this->size()}; i < fnlSize; i++)
            this->data[i] = new Coord{toApp->data[i - this->size()]};
        this->sze = fnlSize;
    }
}

void Array::remove(int idx) {
    if (!this->empty()) {
        if (idx < 0 || idx == this->size() - 1) {
            delete this->data[--this->sze];
            this->data[this->size()] = nullptr;
        } else if (idx < this->size()) {
            delete this->data[idx];
            this->data[idx] = nullptr;
            for (size_t i{static_cast<size_t>(idx)}; i < this->size() - 1; i++) {
                this->data[i] = this->data[i + 1];
            }
            this->sze--;
            for (size_t i{this->size()}; i < this->capcity(); i++)
                this->data[i] = nullptr;
        }
    }
}


void Array::clear() {
    dealloc(this->data, this->sze);
    this->data = alloc(this->capcity());
    this->sze = 0;
}

/*
 * Miscellaneous
 */
int Array::search(const Coord& target) const {
    if (!this->empty())
        for (size_t i{0}; i < this->sze; i++)
            if (this->data[i] == target)
                return i;

    return -1;
}

/*
 * Destructor
 */
Array::~Array() {
    clear();
    delete []data;
}
