/*
 * File: BadSeconds.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 11:23 AM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 2 - BadSeconds Class Header File
 */

#ifndef BADSECONDS_H
#define BADSECONDS_H

class BadSeconds {
private:
    const char *msg;

public:
    BadSeconds(const char *msg) {
        this->msg = msg;
    }

    const char *getMsg() const {
        return this->msg;
    }
};

#endif
