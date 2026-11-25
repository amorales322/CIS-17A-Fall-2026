/*
 * File: Publication.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Magazine Class Implementation
 */

#include "Magazine.h"

Magazine::Magazine() : Publication() {
    this->month = 1;
    this->subPrce = 0.0f;
}

Magazine::Magazine(const string &title, const unsigned short year, const unsigned char month, const unsigned short numPage, const float price, const float subPrce) : Publication(
    title, numPage, year, price) {
    this->month = month;
    this->subPrce = subPrce;
}

size_t Magazine::getMnth() const {
    return this->month;
}

float Magazine::getSbPr() const {
    return this->subPrce;
}

void Magazine::setMnth(const size_t month) {
    this->month = month;
}

void Magazine::setSbPr(const float subPrce) {
    this->subPrce = subPrce;
}

void Magazine::print() const {
    cout << fixed;
    cout << "Magazine Information:\n";
    cout << "Title: " << this->getTtle() << '\n';
    cout << "Publication Date: " << this->getMnth() << '/' << this->getYear() << '\n';
    cout << "# of Pages: " << this->getNPge() << '\n';
    cout << "Magazine Price: $" << setprecision(2) << this->getPrce() << '\n';
    cout << "Yearly Magazine Subscription Price: $" << setprecision(2) << this->getSbPr() << "\n\n";
}
