/*
 * File: Player.h
 * Author: Anthony Morales
 * Created on November 28, 2026, 2:39 PM
 * Purpose: Player Class Header File
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <fstream>  // File Stream Library
#include <iostream> // Input Output Library
#include <string>   // String Library
#include <cstring>  // C String Library
using namespace std;

#include "../FileUtil/fileUtil.h"

class Player {
private:
    unsigned short nWins;
    unsigned short nLoss;
    char *name;

public:
    Player(const string &);

    friend fstream &operator<<(fstream &, const Player *);
    friend fstream &operator>>(fstream &, Player *);

    friend ostream &operator<<(ostream &, const Player *);

    const char *getName() const { return name; }

    // Todo: Implement
    friend void setKPos();

    ~Player() { delete []name; }
};

/*
 * Input Functions
 */
bool getOpt();

const char *getFPth(const string & = "", const string & = "");

const char *getName(size_t);

#endif
