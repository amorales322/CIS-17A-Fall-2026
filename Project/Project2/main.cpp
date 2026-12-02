/*
* File:   main.cpp
 * Author: Anthony Morales
 * Created on November 20, 2026, 6:12 PM
 * Purpose:  CIS-17A Fall 2026 Project 2 - Chess
 */

// System Libraries
#include <iostream> // Input Output Library
#include <fstream>  // File Stream Library
#include <string>   // String Library
#include <cstring>  // C String Library
#include <climits>  // C Numeric Limits Library
using namespace std;

// User Libraries
// Contains Function Prototypes
#include "Array/Array.h"
#include "Board/Board.h"
#include "Coord/Coord.h"
#include "FileUtil/fileUtil.h"
#include "Piece/Piece.h"
#include "Piece/PieceID.h"
#include "Player/Player.h"
#include "Player/PlyrClr.h"
#include "Screen/Screen.h"


// Global Constants not Variables
// Science, Math, Conversions, Dimensions

// Function Prototypes

// Execution begins here at main
int main(int argc, char **argv) {
    // Set random number seed

    // Declare & Initialize Variables
    /*
     * User inputs
     */
    bool inpt{false};

    Coord tgtPce{};
    Coord whereTo{};

    /*
     * Game Save Files
     */
    fstream plyr1;
    fstream plyr2;
    fstream gameDta;

    /*
     * Loading Data
     */
    cout << "Would you like to load a game from a save file?: ";
    inpt = getOpt();
    cin.ignore();
    if (inpt) {
        // Game Save
        cout << "Enter the filename for the game save you would like to load: ";
        opnFile(gameDta, getFPth());
    } else {
        cout << "Enter the filename for the game save you would like to save to: ";
        opnFile(gameDta, getFPth(), true);
    }
    Board *board{};
    if (inpt)
        gameDta >> board;

    cout << "Would you like to load player save data for player 1 from a file?: ";
    inpt = getOpt();
    cin.ignore();
    if (inpt) {
        // Player 1
        cout << "Enter the filename for player 1's data that you would like to load: ";
        opnFile(plyr1, getFPth());
    } else {
        cout << "Enter the filename for player 1's data that you would like to save to: ";
        opnFile(plyr1, getFPth(), true);
    }
    board->white = newPlyr(plyr1, inpt, 1);

    cout << "Would you like to load player save data for player 2 from a file?: ";
    inpt = getOpt();
    cin.ignore();
    if (inpt) {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to load: ";
        opnFile(plyr2, getFPth());
    } else {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to save to: ";
        opnFile(plyr2, getFPth(), true);
    }
    board->black = newPlyr(plyr2, inpt, 2);


    /*
     * Game Arrays
     */
    // Which pieces can move, if limited in some way
    Array *canMove = new Array;
    // Valid positions a piece can move to
    Array *vldMves = new Array;
    // Stores which pieces are putting the king in check
    Array *whoChk = new Array;

    // Stores the location(s) of piece(s) that can interpose between an enemy piece and the king
    Array *canIPos = new Array;
    // Stores the location(s) of where piece(s) can go to in order to interpose
    Array *iPosePs = new Array;

    // Map/Process the Inputs -> Outputs
    if (inpt) {
        cout << board->white << '\n';
        cout << board->black << '\n';
    }
    do {
        /*
         * Main Game Loop
         */
        do {
            drawBrd(board);
            board->chkDPos();
            if (!board->isDedPs()) {
                if (board->whoChk() == board->whosTrn()) {
                    if (board->whoChk() == PlyrClr::WHITE)
                        vldMves = sfeMves(board, board->wKngPos, whoChk);
                    else
                        vldMves = sfeMves(board, board->bKngPos, whoChk);

                    // If no safe spaces remain after this elimination process ends, the game ends
                    if (vldMves->empty())
                        board->setCkmt(board->whosTrn());
                    else if (board->whosTrn() == PlyrClr::WHITE)
                        canMove->push_back(board->wKngPos);
                    else
                        canMove->push_back(board->bKngPos);

                    // If the king is just in check and not in checkmate
                    if (board->whoCkmt() == PlyrClr::NONE) {
                        /*
                         * Two scenarios can occur
                         * 1. If the king is in check by one piece, then a piece can potentially interpose between the king and the enemy piece, and we calculate this
                         * 2. If the king is in check by multiple pieces, then no piece cannot interpose between the multiple pieces and the king, and we just skip to the player input
                         */
                        if (whoChk->size() == 1) {
                            if (board->whosTrn() == PlyrClr::WHITE)
                                pceIntr(board, board->wKngPos, (*whoChk)[0], canIPos, iPosePs, board->whosTrn());
                            else
                                pceIntr(board, board->bKngPos, (*whoChk)[0], canIPos, iPosePs, board->whosTrn());
                            if (!canIPos->empty())
                                canMove->push_back(canIPos);
                        }

                        // Get Piece to Move
                        cout << (board->whosTrn() == PlyrClr::WHITE ? board->white->getName() : board->black->getName()) <<
                                ", your king is in check! Enter which piece you would like to move (-1 to surrender, -2 to save & quit): ";
                        cin >> tgtPce;
                        while (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2} && !vldMove(tgtPce, canMove)) {
                            cout << "Invalid selection, select a new piece to move: ";
                            cin >> tgtPce;
                        }
                        if (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2}) {
                            /*
                             * Get where to move piece
                             */
                            cout << "Where would you like to move your " << board->getName(tgtPce) << " to: ";
                            cin >> whereTo;
                            // If king is selected
                            if (canMove->search(tgtPce) == 0) {
                                while (!vldMove(whereTo, vldMves)) {
                                    cout << "Cannot move your " << board->getName(tgtPce) << " here, enter new spot to move your " << board->getName(tgtPce) << " to: ";
                                    cin >> whereTo;
                                }
                            } else {
                                // While the target location is not the valid location the interposing piece can move to
                                while (whereTo != (*iPosePs)[canIPos->search(tgtPce)]) {
                                    cout << "Cannot move your " << board->getName(tgtPce) << " here, enter new spot to move your " << board->getName(tgtPce) << " to: ";
                                    cin >> whereTo;
                                }
                            }
                        } else {
                            if (tgtPce == Coord{-1, -1})
                                board->setSurr(board->whosTrn());
                            else if (tgtPce == Coord{-2, -2})
                                board->setExit(board->whosTrn());
                        }
                    }
                } else {
                    board->setStlm(stlmte(board, board->whosTrn()));
                    if (!board->isStlm()) {
                        cout << (board->whosTrn() == PlyrClr::WHITE ? board->white->getName() : board->black->getName()) <<
                                ", enter which piece you would like to move (-1 to surrender, -2 to save & quit): ";
                        do {
                            cin >> tgtPce;
                            while (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2} && (
                                       board->getPce(tgtPce)->isEmpty() || board->getPce(tgtPce)->whosPce() != board->whosTrn())) {
                                cout << "Invalid selection, enter a new piece that you would like to move: ";
                                cin >> tgtPce;
                            }
                            if (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2}) {
                                switch (board->getPce(tgtPce)->pceType()) {
                                    case PieceID::KING:
                                        vldMves = sfeMves(board, tgtPce);
                                        break;
                                    case PieceID::QUEEN:
                                        lineMov(board, false, false, tgtPce, vldMves);
                                        diagMov(board, false, false, tgtPce, vldMves);
                                        break;
                                    case PieceID::ROOK:
                                        lineMov(board, false, false, tgtPce, vldMves);
                                        break;
                                    case PieceID::BISHOP:
                                        diagMov(board, false, false, tgtPce, vldMves);
                                        break;
                                    case PieceID::KNIGHT:
                                        knitMov(board, false, false, tgtPce, vldMves);
                                        break;
                                    case PieceID::PAWN:
                                        pawnMov(board, false, false, tgtPce, vldMves);
                                        break;
                                }
                                if (vldMves->empty())
                                    cout << "This piece cannot move anywhere at the moment, enter a new piece you would like to move: ";
                            } else {
                                if (tgtPce == Coord{-1, -1})
                                    board->setSurr(board->whosTrn());
                                else if (tgtPce == Coord{-2, -2})
                                    board->setExit(board->whosTrn());
                            }
                        } while (vldMves->empty() && board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE);

                        if (board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE) {
                            cout << "Where would you like to move your " << board->getName(tgtPce) << " to (Can move to: " << vldMves << "): ";
                            cin >> whereTo;
                            while (!vldMove(whereTo, vldMves)) {
                                cout << "Cannot move your " << board->getName(tgtPce) << " here, enter new spot to move your " << board->getName(tgtPce) << " to: ";
                                cin >> whereTo;
                            }
                        }
                    }
                }

                if (board->whoCkmt() == PlyrClr::NONE && !board->isStlm() && board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE) {
                    board->getPce(tgtPce)->fstMove = false;
                    if (board->getPce(tgtPce)->pceType() == PieceID::KING) {
                        if (board->whosTrn() == PlyrClr::WHITE)
                            board->wKngPos = whereTo;
                        else
                            board->bKngPos = whereTo;
                    }
                    if (board->getPce(tgtPce)->pceType() == PieceID::PAWN && (whereTo.row() == 1 || whereTo.row() == 8))
                        board->getPce(tgtPce)->pmtePce();
                    board->mvePce(tgtPce, whereTo);

                    if (board->whosTrn() == PlyrClr::WHITE) {
                        if (!sfeSpce(board, board->bKngPos, PlyrClr::BLACK))
                            board->setChk(PlyrClr::BLACK);
                        else
                            board->setChk(PlyrClr::NONE);
                    } else {
                        if (!sfeSpce(board, board->wKngPos, PlyrClr::WHITE))
                            board->setChk(PlyrClr::WHITE);
                        else
                            board->setChk(PlyrClr::NONE);
                    }
                    board->setTrn(board->whosTrn() == PlyrClr::WHITE ? PlyrClr::BLACK : PlyrClr::WHITE);
                }
            }
            clrScrn();
            canMove->clear();
            vldMves->clear();
            whoChk->clear();
            canIPos->clear();
            iPosePs->clear();
        } while (board->whoCkmt() == PlyrClr::NONE && !board->isStlm() && !board->isDedPs() && board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE);

        /*
         * Game Ending
         */
        if (board->whoCkmt() != PlyrClr::NONE || board->whoSurr() != PlyrClr::NONE) {
            if (board->whoCkmt() != PlyrClr::NONE)
                cout << "Game over, " << (board->whoCkmt() == PlyrClr::WHITE ? board->black->getName() : board->white->getName()) << " wins!.\n";
            if (board->whoSurr() != PlyrClr::NONE)
                cout << (board->whoSurr() == PlyrClr::WHITE ? board->white->getName() : board->black->getName()) << " has chosen to surrender, " << (
                    board->whoSurr() == PlyrClr::WHITE ? board->black->getName() : board->white->getName()) << " wins!.\n";
            if (board->whoCkmt() == PlyrClr::WHITE || board->whoSurr() == PlyrClr::WHITE) {
                board->white->nLoss++;
                board->black->nWins++;
            } else {
                board->white->nWins++;
                board->black->nLoss++;
            }
        }
        if (board->isStlm())
            cout << "Stalemate detected, game over.\n";
        if (board->isDedPs())
            cout << "Dead position detected, game over.\n";
        switch (board->whoExit()) {
            case PlyrClr::NONE:
                cout << "Would you like to start a new game (Y) or save & quit (N)?: ";
                inpt = getOpt();
                board->rstBrd();
                break;
            case PlyrClr::WHITE:
                cout << board->white->getName() << " has requested to end the game, would you like to end the game " << board->black->getName() << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
            case PlyrClr::BLACK:
                cout << board->black->getName() << " has requested to end the game, would you like to end the game " << board->white->getName() << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
        }
    } while (inpt);

    // Display Inputs/Outputs
    cout << board->white << '\n';
    cout << board->black << '\n';

    // Clean up memory and files
    cout << "Saving game...\n";
    gameDta << board;
    plyr1 << board->white;
    plyr2 << board->black;

    delete board;

    plyr1.close();
    plyr2.close();
    gameDta.close();

    // Exit the Program
    return 0;
}



