/*
* File:   Participant.h
 * Author: Anthony Morales
 * Created on November 20, 2026, 11:40 PM
 * Purpose:  Participant Class Header File
 */

#ifndef PARTICIPANT_H
#define PARTICIPANT_H

#include <string> // String Library
using namespace std;

class Participant {
private:
    const char *fstName;
    const char *lstName;
    const char *org;
    size_t serNum;

    static size_t ttlCand;

public:
    Participant();

    Participant(const string &, const string &, const string &);

    void setRec(const string & = string(), const string & = string(), const string & = string());

    void getRec() const;

    static void getTtl() {
        cout << "Total # of Participants: " << ttlCand << '\n';
    }
};


#endif
