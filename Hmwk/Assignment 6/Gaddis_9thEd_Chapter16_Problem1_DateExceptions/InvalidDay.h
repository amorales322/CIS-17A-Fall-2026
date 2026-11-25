/*
 * File: InvalidDay.h
 * Author: Anthony Morales
 * Created on November 24, 2026, 1:50 PM
 * Purpose: InvalidDay Class Header File
 */

#ifndef INVALIDDAY_H
#define INVALIDDAY_H


class InvalidDay {
private:
    const char *message;

public:
    InvalidDay(const char *error) {
        this->message = error;
    }

    const char *getMsg() const {
        return message;
    }
};


#endif
