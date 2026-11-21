/*
* File:   RadioReceiver.cpp
 * Author: Anthony Morales
 * Created on November 19, 2026, 6:37 PM
 * Purpose: RadioReceiver Class Implementation
 */

#include <iostream>
using namespace std;

#include "RadioReceiver.h"

BroadcastStation &RadioReceiver::gtFavSt(const size_t stNum) {
    if (stNum > 2 || stNum == 0)
        return this->fvortes[1];
    return this->fvortes[stNum - 1];
}

void RadioReceiver::stFavSt(const size_t stNum, const BroadcastStation &newSt) {
    if (stNum > 2 || stNum == 0)
        this->fvortes[1] = newSt;
    this->fvortes[stNum - 1] = newSt;
}

void RadioReceiver::streFav(const size_t slot) {
    if (slot > 2 || slot == 0)
        this->fvortes[1] = this->curStat;
    this->fvortes[slot - 1] = this->curStat;
}

void RadioReceiver::slctFav(const size_t slot) {
    if (slot > 2 || slot == 0)
        this->curStat = this->fvortes[1];
    this->curStat = this->fvortes[slot - 1];
}

void RadioReceiver::prntSte() const {
    cout << "Radio Receiver\n";
    cout << "Current Volume: " << static_cast<int>(this->volume) << "\n";
    cout << "Current Station:\n";
    this->curStat.print();
    cout << "\nChannel Presets:\n";
    cout << "Preset 1:\n";
    this->fvortes[0].print();
    cout << "\nPreset 2:\n";
    this->fvortes[1].print();
}
