/*
 * File: Publication.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Publication Class Implementation
 */

#include "Publication.h"


Publication::Publication() {
    this->title = string("Unknown");
    this->numPage = 0;
    this->year = 0;
    this->price = 0.0f;
}

Publication::Publication(const string &name, const unsigned short numPage, const unsigned short year, const float price) {
    this->title = name;
    this->numPage = numPage;
    this->year = year;
    this->price = price;
}

const char *Publication::getTtle() const {
    return this->title.c_str();
}

unsigned short Publication::getNPge() const {
    return this->numPage;
}

unsigned short Publication::getYear() const {
    return this->year;
}

float Publication::getPrce() const {
    return this->price;
}

void Publication::setTtle(const string &name) {
    this->title = name;
}

void Publication::setNPge(const unsigned short nPage) {
    this->numPage = nPage;
}

void Publication::setYear(const unsigned short year) {
    this->year = year;
}

void Publication::setPrce(const float price) {
    this->price = price;
}


void Publication::print() const {
    cout << fixed;
    cout << "Publication Information:\n";
    cout << "Title: " << this->getTtle() << '\n';
    cout << "# of Pages: " << this->getNPge() << '\n';
    cout << "Year: " << this->getYear() << '\n';
    cout << "Price: $" << setprecision(2) << this->getPrce() << "\n\n";
}
