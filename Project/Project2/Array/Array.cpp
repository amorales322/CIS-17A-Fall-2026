/*
 * File: Array.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 6:16 PM
 * Purpose: Array Class Implementation File
 */

#include "Array.h"

/*
 * Utility Memory Allocator/Deallocator/Copy/Resize Functions
 */
Coord **Array::alloc(size_t s) {
    s = s >= 2 ? s : DEFSIZE;

    // Todo: Memory Allocation Error
    Coord **newArry = new Coord *[s];
    for (size_t i{0}; i < s; ++i)
        newArry[i] = nullptr;

    return newArry;
}

void Array::dealloc(Coord **array, const size_t s) {
    for (size_t i{0}; i < s; ++i)
        delete array[i];

    delete []array;
}

Coord **Array::newCopy(const Array &a) {
    Coord **cpy = alloc(a.capcity());
    for (size_t i{0}; i < a.size(); ++i)
        cpy[i] = new Coord{a[i]};
    return cpy;
}

void Array::resize(const size_t newSize) {
    Coord **newData = alloc(newSize);
    for (size_t i{0}; i < this->size(); ++i)
        newData[i] = this->data[i];

    delete []this->data;
    this->data = newData;
    this->capcty = newSize;
}

/*
 * Constructors
 */
Array::Array(size_t s) {
    s = s >= 2 ? s : DEFSIZE;
    this->data = alloc(s);
    this->capcty = s;
    this->sze = 0;
}

/*
 * Operator Overloads
 */
Coord *Array::operator[](const size_t i) const {
    // Todo: Implement Subscript Error
    return this->data[i];
}

Array &Array::operator=(const Array *toAssign) {
    return *this = *toAssign;
}

Array &Array::operator=(const Array &toCopy) {
    if (this == &toCopy)
        return *this;
    dealloc(this->data, this->size());

    this->data = newCopy(toCopy);
    this->capcty = toCopy.capcity();
    this->sze = toCopy.size();

    return *this;
}

ostream &operator<<(ostream &out, const Array *array) {
    if (!array->empty())
        for (size_t i{0}; i < array->size(); ++i)
            out << array->data[i] << (i < array->size() - 1 ? ", " : "");
    else
        out << "None";
    return out;
}

/*
 * Array Modifiers
 */
void Array::push_back(const Coord *const coord) {
    if (this->size() >= this->capcity())
        this->resize(this->capcity() + Array::DEFSIZE);
    this->data[this->sze++] = new Coord{coord};
}

void Array::push_back(const Array *const toApp) {
    if (!toApp->empty()) {
        const size_t fnlSize{this->size() + toApp->size()};

        if (this->capcity() < fnlSize)
            resize(fnlSize);
        for (size_t i{this->size()}; i < fnlSize; ++i)
            this->data[i] = new Coord{toApp->data[i - this->size()]};
        this->sze = fnlSize;
    }
}

void Array::remove(const size_t idx) {
    if (!this->empty()) {
        // If removing the last index
        if (idx == this->size() - 1) {
            delete this->data[--this->sze];
            this->data[this->size()] = nullptr;
        } else if (idx < this->size()) {
            // If removing an index within the array and not at the end
            delete this->data[idx];
            this->data[idx] = nullptr;

            // Start at the index removed and pull the next element into the current slot
            for (size_t i{idx}; i < this->size() - 1; ++i)
                this->data[i] = this->data[i + 1];
            --this->sze;

            // Make sure empty array slots are set to nullptr
            for (size_t i{this->size()}; i < this->capcity(); ++i)
                this->data[i] = nullptr;
        }
    }
}


void Array::clear() {
    dealloc(this->data, this->size());
    this->data = alloc(this->capcity());
    this->sze = 0;
}

/*
 * Searching Function
 */
int Array::search(const Coord &target) const {
    if (!this->empty())
        for (size_t i{0}; i < this->size(); ++i)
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
