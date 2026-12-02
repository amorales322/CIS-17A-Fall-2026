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
    /*
     * Constructor
     */
    Player() : nWins{0}, nLoss{0}, name{nullptr} {}

    /*
     * Operator Overloads
     */
    friend fstream &operator<<(fstream &, const Player *);
    friend fstream &operator>>(fstream &, Player *);

    friend ostream &operator<<(ostream &, const Player *);

    /*
     * Getters
     */
    const char *getName() const { return this->name; }
    unsigned short getWins() const { return this->nWins; }
    unsigned short getLoss() const { return this->nLoss; }

    /*
     * Setters
     */
    void incWin() { ++this->nWins; }
    void incLoss() { ++this->nLoss; }
    void setName(char *nme) { this->name = nme; }

    /*
     * Deallocator
     */
    ~Player() { delete []this->name; }
};

/*
 * Input Functions
 */
bool getOpt();

const char *getFPth(const char * = "", const char * = "");

char *getName(size_t);

#endif
