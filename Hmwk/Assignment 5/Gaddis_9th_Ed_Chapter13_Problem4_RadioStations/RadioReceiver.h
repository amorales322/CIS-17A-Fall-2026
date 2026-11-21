/*
* File:   RadioReceiver.h
 * Author: Anthony Morales
 * Created on November 19, 2026, 6:37 PM
 * Purpose: RadioReceiver Class Header File
 */

#ifndef RADIORECEIVER_H
#define RADIORECEIVER_H

#include "BroadcastStation.h"


class RadioReceiver {
private:
    unsigned char volume;
    BroadcastStation curStat;
    BroadcastStation fvortes[2];

public:
    RadioReceiver() {
        this->volume = 50;
    }

    unsigned char getVol() const {
        return this->volume;
    }

    void setVol(const unsigned char vol) {
        this->volume = vol;
    }

    BroadcastStation &gtcurSt() {
        return this->curStat;
    }

    void stCurSt(const BroadcastStation &newSt) {
        this->curStat = newSt;
    }

    BroadcastStation &gtFavSt(size_t);

    void stFavSt(size_t, const BroadcastStation &);

    void incVol() {
        this->volume++;
    }

    void decVol() {
        this->volume--;
    }

    void incFreq() {
        this->curStat.setFreq(this->curStat.getFreq() + 0.2f);
    }

    void decFreq() {
        this->curStat.setFreq(this->curStat.getFreq() - 0.2f);
    }

    void streFav(size_t);

    void slctFav(size_t);

    void prntSte() const;
};


#endif
