/*
 * File: Book.cpp
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Book Class Implementation
 */

#include "Book.h"

Book::Book() : Publication() {
    this->author = string("Unknown");
}

Book::Book(const string &title, const string &author, const unsigned short numPage, const unsigned short year, const float price) : Publication(title, numPage, year, price) {
    this->author = author;
}

const char *Book::getAuth() const {
    return this->author.c_str();
}

void Book::setAuth(const string &author) {
    this->author = author;
}

void Book::print() const {
    cout << fixed;
    cout << "Book Information:\n";
    cout << "Title: " << this->getTtle() << '\n';
    cout << "Author: " << this->author << '\n';
    cout << "# of Pages: " << this->getNPge() << '\n';
    cout << "Year: " << this->getYear() << '\n';
    cout << "Price: $" << setprecision(2) << this->getPrce() << "\n\n";
}
