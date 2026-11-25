/*
 * File: Book.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 12:47 PM
 * Purpose: Gaddis 9th Ed. Chapter 15 Problem 6 - Book Class Header File
 */

#ifndef BOOK_H
#define BOOK_H

#include "Publication.h"

class Book : public Publication {
private:
    string author;

public:
    Book();

    Book(const string &, const string &, unsigned short, unsigned short, float);

    const char *getAuth() const;

    void setAuth(const string &);

    void print() const override;
};


#endif
