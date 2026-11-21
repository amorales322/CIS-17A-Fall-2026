/*
* File:   NumDays.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 2:07 PM
 * Purpose:  NumDays Class Implementation
 */

#include "NumDays.h"

NumDays &NumDays::operator=(const size_t newHrs) {
    this->numHrs = newHrs;
    return *this;
}

NumDays &NumDays::operator++() {
    this->numHrs++;
    return *this;
}

NumDays NumDays::operator++(int) {
    NumDays temp{*this};
    ++*this;
    return temp;
}

NumDays &NumDays::operator--() {
    this->numHrs--;
    return *this;
}

NumDays NumDays::operator--(int) {
    NumDays temp{*this};
    --*this;
    return temp;
}
