/*
 * File: BadHour.h
 * Author: Anthony Morales
 * Created on November 25, 2026, 11:23 AM
 * Purpose: Gaddis 9th Ed. Chapter 16 Problem 2 - BadHour Class Header File
 */

#ifndef BADHOUR_H
#define BADHOUR_H

class BadHour {
private:
    const char *msg;

public:
    BadHour(const char *msg) {
        this->msg = msg;
    }

    const char *getMsg() const {
        return this->msg;
    }
};

#endif
