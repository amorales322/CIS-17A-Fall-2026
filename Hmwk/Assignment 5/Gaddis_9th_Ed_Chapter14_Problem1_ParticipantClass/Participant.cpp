/*
* File:   Participant.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 11:40 PM
 * Purpose:  Participant Class Implementation
 */

#include <iostream>

#include "Participant.h"

size_t Participant::ttlCand = 0;

Participant::Participant() {
    this->fstName = "John";
    this->lstName = "Doe";
    this->org = "Unknown Organization";
    this->serNum = ++ttlCand;
}

Participant::Participant(const string &fstName, const string &lstName, const string &org) {
    this->fstName = fstName.c_str();
    this->lstName = lstName.c_str();
    this->org = org.c_str();
    this->serNum = ++ttlCand;
}

void Participant::setRec(const string &fstName, const string &lstName, const string &org) {
    if (!fstName.empty())
        this->fstName = fstName.c_str();
    if (!lstName.empty())
        this->lstName = lstName.c_str();
    if (!org.empty())
        this->org = org.c_str();
}

void Participant::getRec() const {
    cout << "Participant Information:\n";
    cout << "Name: " << this->fstName << " " << this->lstName << '\n';
    cout << "Organization: " << this->org << '\n';
    cout << "Serial Number: " << this->serNum << '\n';
}