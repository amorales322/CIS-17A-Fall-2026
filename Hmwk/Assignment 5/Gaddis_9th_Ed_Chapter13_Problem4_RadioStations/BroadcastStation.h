/*
 * File:   BroadcastStation.h
 * Author: Anthony Morales
 * Created on November 19, 2026, 6:37 PM
 * Purpose: BroadcastStation Class Header File
 */

#ifndef BROADCASTSTATION_H
#define BROADCASTSTATION_H

#include <string> // String Library
using namespace std;

enum class BNDTYPE { AM, FM };

class BroadcastStation {
private:
    string name;
    float stFreq;
    BNDTYPE band;
    string genre;

public:
    // Default Constructor
    BroadcastStation();

    BroadcastStation(const char *, float, BNDTYPE, const char *);

    const char *getName() const {
        return this->name.c_str();
    }

    void setName(const string &newName) {
        this->name = newName;
    }

    float getFreq() const {
        return this->stFreq;
    }

    void setFreq(float);

    BNDTYPE getBand() const {
        return this->band;
    }

    void setBand(BNDTYPE);

    const char *getGnre() const {
        return this->genre.c_str();
    }

    void setGnre(const string &newGnre) {
        this->genre = newGnre;
    }

    void print() const;
};

#endif
