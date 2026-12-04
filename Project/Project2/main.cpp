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
using namespace std;

// User Libraries
#include "Array/Array.h"
#include "Board/Board.h"
#include "Coord/Coord.h"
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
     * Board/Player Variables
     */
    Player *p1 = new Player;
    Player *p2 = new Player;
    Board *board = new Board{p1, p2};

    /*
     * Loading Data
     */
    cout << "Would you like to load player save data for player 1 from a file?: ";
    inpt = getOpt();
    if (inpt) {
        // Player 1
        cout << "Enter the filename for player 1's data that you would like to load: ";
        opnFile(plyr1, getFPth());
        plyr1 >> p1;
    } else {
        cout << "Enter the filename for player 1's data that you would like to save to: ";
        opnFile(plyr1, getFPth(), true);
        p1->setName(getName(1));
    }

    cout << "Would you like to load player save data for player 2 from a file?: ";
    inpt = getOpt();
    if (inpt) {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to load: ";
        opnFile(plyr2, getFPth());
        plyr2 >> p2;
    } else {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to save to: ";
        opnFile(plyr2, getFPth(), true);
        p2->setName(getName(2));
    }

    cout << "Would you like to load a game from a save file?: ";
    inpt = getOpt();
    if (inpt) {
        // Game Save
        cout << "Enter the filename for the game save you would like to load: ";
        opnFile(gameDta, getFPth());
        gameDta >> board;
    } else {
        cout << "Enter the filename for the game save you would like to save to: ";
        opnFile(gameDta, getFPth(), true);
    }

    // Screen class instance
    Screen *display = Screen::getScrn(board);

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

    /*
     * Other Variables
     */
    PlyrClr whoTurn;

    // Map/Process the Inputs -> Outputs
    if (inpt)
        cout << board->getPlyr(PlyrClr::WHITE) << '\n' << board->getPlyr(PlyrClr::BLACK) << '\n';
    do {
        /*
         * Main Game Loop
         */
        do {
            display->drawBrd();
            board->chkDPos();

            if (!board->isDedPs()) {
                whoTurn = board->whosTrn();
                if (board->whoChk() == whoTurn) {
                    // Todo: Fix to account for piece interposing
                    *vldMves = board->sfeMves(board->gtKngPs(board->whoChk()), whoChk);

                    // If no safe spaces remain after this elimination process ends, the game ends
                    if (vldMves->empty())
                        board->setCkmt(whoTurn);
                    else
                        canMove->push_back(board->gtKngPs(whoTurn));

                    // If the king is just in check and not in checkmate
                    if (board->whoCkmt() == PlyrClr::NONE) {
                        /*
                         * Two scenarios can occur
                         * 1. If the king is in check by one piece, then a piece can potentially interpose between the king and the enemy piece, and we calculate this
                         * 2. If the king is in check by multiple pieces, then no piece cannot interpose between the multiple pieces and the king, and we just skip to the player input
                         */
                        if (whoChk->size() == 1) {
                            board->pceIntr(board->gtKngPs(whoTurn), *(*whoChk)[0], canIPos, iPosePs, whoTurn);
                            if (!canIPos->empty())
                                canMove->push_back(canIPos);
                        }

                        // Get Piece to Move
                        cout << board->getPlyr(whoTurn)->getName() << ", your king is in check! Enter which piece you would like to move (-1 to surrender, -2 to save & quit): ";
                        cin >> tgtPce;
                        while (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2} && canMove->search(tgtPce) == -1) {
                            cout << "Invalid selection, select a new piece to move: ";
                            cin >> tgtPce;
                        }
                        if (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2}) {
                            /*
                             * Get where to move piece
                             */
                            cout << "Where would you like to move your " << board->getPce(tgtPce)->getName() << " to: ";
                            cin >> whereTo;
                            // If king is selected
                            if (canMove->search(tgtPce) == 0) {
                                while (vldMves->search(whereTo) == -1) {
                                    cout << "Cannot move your " << board->getPce(tgtPce)->getName() << " here, enter new spot to move your " << board->getPce(tgtPce)->getName() <<
                                            " to: ";
                                    cin >> whereTo;
                                }
                            } else {
                                // While the target location is not the valid location the interposing piece can move to
                                while (whereTo != *(*iPosePs)[canIPos->search(tgtPce)]) {
                                    cout << "Cannot move your " << board->getPce(tgtPce)->getName() << " here, enter new spot to move your " << board->getPce(tgtPce)->getName() <<
                                            " to: ";
                                    cin >> whereTo;
                                }
                            }
                        } else {
                            if (tgtPce == Coord{-1, -1})
                                board->setSurr(whoTurn);
                            else if (tgtPce == Coord{-2, -2})
                                board->setExit(whoTurn);
                        }
                    }
                } else {
                    board->chkStlm();
                    if (!board->isStlm()) {
                        cout << board->getPlyr(whoTurn)->getName() << ", enter which piece you would like to move (-1 to surrender, -2 to save & quit): ";
                        do {
                            cin >> tgtPce;
                            while (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2} && (board->getPce(tgtPce)->isEmpty() || board->getPce(tgtPce)->whosPce() != whoTurn)) {
                                cout << "Invalid selection, enter a new piece that you would like to move: ";
                                cin >> tgtPce;
                            }
                            if (tgtPce != Coord{-1, -1} && tgtPce != Coord{-2, -2}) {
                                switch (board->getPce(tgtPce)->pceType()) {
                                    case PieceID::KING:
                                        *vldMves = board->sfeMves(tgtPce);
                                        break;
                                    case PieceID::QUEEN:
                                        *vldMves = board->lineMov(false, false, tgtPce);
                                        vldMves->push_back(board->diagMov(false, false, tgtPce));
                                        break;
                                    case PieceID::ROOK:
                                        *vldMves = board->lineMov(false, false, tgtPce);
                                        break;
                                    case PieceID::BISHOP:
                                        *vldMves = board->diagMov(false, false, tgtPce);
                                        break;
                                    case PieceID::KNIGHT:
                                        *vldMves = board->knitMov(false, false, tgtPce);
                                        break;
                                    case PieceID::PAWN:
                                        *vldMves = board->pawnMov(false, false, tgtPce);
                                        break;
                                    default:
                                        cout << "Error.\n";
                                }
                                if (vldMves->empty())
                                    cout << "This piece cannot move anywhere at the moment, enter a new piece you would like to move: ";
                            } else {
                                if (tgtPce == Coord{-1, -1})
                                    board->setSurr(whoTurn);
                                else if (tgtPce == Coord{-2, -2})
                                    board->setExit(whoTurn);
                            }
                        } while (vldMves->empty() && board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE);

                        if (board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE) {
                            cout << "Where would you like to move your " << board->getPce(tgtPce)->getName() << " to (Can move to: " << vldMves << "): ";
                            cin >> whereTo;
                            while (vldMves->search(whereTo) == -1) {
                                cout << "Cannot move your " << board->getPce(tgtPce)->getName() << " here, enter new spot to move your " << board->getPce(tgtPce)->getName() <<
                                        " to: ";
                                cin >> whereTo;
                            }
                        }
                    }
                }

                if (board->whoCkmt() == PlyrClr::NONE && !board->isStlm() && board->whoSurr() == PlyrClr::NONE && board->whoExit() == PlyrClr::NONE) {
                    if (board->getPce(tgtPce)->pceType() == PieceID::KING)
                        board->stKngPs(whoTurn, whereTo);

                    if (board->getPce(tgtPce)->pceType() == PieceID::PAWN && (whereTo.getRow() == 1 || whereTo.getRow() == 8))
                        board->getPce(tgtPce)->pmtePce();

                    board->mvePce(tgtPce, whereTo);

                    if (whoTurn == PlyrClr::WHITE) {
                        if (!board->sfeSpce(board->gtKngPs(PlyrClr::BLACK), PlyrClr::BLACK))
                            board->setChk(PlyrClr::BLACK);
                        else
                            board->setChk(PlyrClr::NONE);
                    } else {
                        if (!board->sfeSpce(board->gtKngPs(PlyrClr::WHITE), PlyrClr::WHITE))
                            board->setChk(PlyrClr::WHITE);
                        else
                            board->setChk(PlyrClr::NONE);
                    }
                    board->setTrn(whoTurn == PlyrClr::WHITE ? PlyrClr::BLACK : PlyrClr::WHITE);
                }
            }
            display->clrScrn();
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
                cout << "Game over, " << (board->whoCkmt() == PlyrClr::WHITE ? board->getPlyr(PlyrClr::BLACK)->getName() : board->getPlyr(PlyrClr::WHITE)->getName()) <<
                        " wins!.\n";
            if (board->whoSurr() != PlyrClr::NONE)
                cout << board->getPlyr(board->whoSurr())->getName() << " has chosen to surrender, " << (board->whoSurr() == PlyrClr::WHITE
                                                                                                            ? board->getPlyr(PlyrClr::BLACK)->getName()
                                                                                                            : board->getPlyr(PlyrClr::WHITE)->getName()) << " wins!.\n";
            if (board->whoCkmt() == PlyrClr::WHITE || board->whoSurr() == PlyrClr::WHITE) {
                board->getPlyr(PlyrClr::WHITE)->incLoss();
                board->getPlyr(PlyrClr::BLACK)->incWin();
            } else {
                board->getPlyr(PlyrClr::WHITE)->incWin();
                board->getPlyr(PlyrClr::BLACK)->incLoss();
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
                cout << board->getPlyr(PlyrClr::WHITE)->getName() << " has requested to end the game, would you like to end the game " << board->getPlyr(PlyrClr::BLACK)->getName()
                        << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
            case PlyrClr::BLACK:
                cout << board->getPlyr(PlyrClr::BLACK)->getName() << " has requested to end the game, would you like to end the game " << board->getPlyr(PlyrClr::WHITE)->getName()
                        << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
        }
    } while (inpt);

    // Display Inputs/Outputs
    cout << board->getPlyr(PlyrClr::WHITE) << '\n';
    cout << board->getPlyr(PlyrClr::BLACK) << '\n';

    // Clean up memory and files
    cout << "Saving game...\n";
    gameDta << board;
    plyr1 << board->getPlyr(PlyrClr::WHITE);
    plyr2 << board->getPlyr(PlyrClr::BLACK);

    delete board;
    delete p1;
    delete p2;
    delete canMove;
    delete vldMves;
    delete whoChk;
    delete canIPos;
    delete iPosePs;

    plyr1.close();
    plyr2.close();
    gameDta.close();

    // Exit the Program
    return 0;
}
