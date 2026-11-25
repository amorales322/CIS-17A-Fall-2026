/*
 * File: InvalidMonth.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 1:50 PM
 * Purpose: InvalidMonth Class Header File
 */

#ifndef INVALIDMONTH_H
#define INVALIDMONTH_H


class InvalidMonth {
private:
    const char *message;

public:
    InvalidMonth(const char *error) {
        this->message = error;
    }

    const char *getMsg() const {
        return message;
    }
};


#endif
