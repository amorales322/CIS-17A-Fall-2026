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
using namespace std;

#include "../FileUtil/fileUtil.h"

class Player {
private:
    unsigned short nWins;
    unsigned short nLoss;
    string name;

public:
    Player() : nWins{0}, nLoss{0} {}
    Player(const string &name) : nWins{0}, nLoss{0}, name{name} {}

    friend fstream &operator<<(fstream &, Player *);
    friend fstream &operator>>(fstream &, Player *);

    friend ostream &operator<<(ostream &, Player *);

    const char *getName() const { return name.c_str(); }

    friend void setKPos();
};

/*
 * Input Functions
 */
bool getOpt();

const char *getFPth(const string & = "", const string & = "");

const char *getPlNm(size_t);

#endif
