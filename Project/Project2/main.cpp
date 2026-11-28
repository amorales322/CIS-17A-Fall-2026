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
#include "ASCII.h"
#include "Board/Board.h"
#include "Coord/Coord.h"
#include "fileUtil.h"
#include "moveCalculations.h"
#include "Piece/Piece.h"
#include "PieceID.h"
#include "Player.h"
#include "PlyrClr.h"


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
    string flePth1;
    string flePth2;
    string flePth3;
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
        flePth1 = getFPth();
        opnFile(gameDta, flePth1);
    } else {
        cout << "Enter the filename for the game save you would like to save to: ";
        flePth1 = getFPth();
        opnFile(gameDta, flePth1, true);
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
        flePth2 = getFPth(flePth1);
        opnFile(plyr1, flePth2);
    } else {
        cout << "Enter the filename for player 1's data that you would like to save to: ";
        flePth2 = getFPth(flePth1);
        opnFile(plyr1, flePth2, true);
    }
    board->white = newPlyr(plyr1, inpt, 1);

    cout << "Would you like to load player save data for player 2 from a file?: ";
    inpt = getOpt();
    cin.ignore();
    if (inpt) {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to load: ";
        flePth3 = getFPth(flePth1, flePth2);
        opnFile(plyr2, flePth3);
    } else {
        // Player 2
        cout << "Enter the filename for player 2's data that you would like to save to: ";
        flePth3 = getFPth(flePth1, flePth2);
        opnFile(plyr2, flePth3, true);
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
    if (inpt)
        ptPlrSt(board->white, board->black);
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
                        cout << (board->whosTrn() == PlyrClr::WHITE ? board->white->name : board->black->name) <<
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
                        cout << (board->whosTrn() == PlyrClr::WHITE ? board->white->name : board->black->name) <<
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
                cout << "Game over, " << (board->whoCkmt() == PlyrClr::WHITE ? board->black->name : board->white->name) << " wins!.\n";
            if (board->whoSurr() != PlyrClr::NONE)
                cout << (board->whoSurr() == PlyrClr::WHITE ? board->white->name : board->black->name) << " has chosen to surrender, " << (board->whoSurr() == PlyrClr::WHITE
                    ? board->black->name : board->white->name) << " wins!.\n";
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
                cout << board->white->name << " has requested to end the game, would you like to end the game " << board->black->name << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
            case PlyrClr::BLACK:
                cout << board->black->name << " has requested to end the game, would you like to end the game " << board->white->name << " (Y or N)?: ";
                inpt = !getOpt();
                if (inpt)
                    board->setExit(PlyrClr::NONE);
                break;
        }
    } while (inpt);

    // Display Inputs/Outputs
    ptPlrSt(board->white, board->black);

    // Clean up memory and files
    cout << "Saving game...\n";
    toFile(gameDta, plyr1, plyr2, board);

    delete board;

    plyr1.close();
    plyr2.close();
    gameDta.close();

    // Exit the Program
    return 0;
}


/*
 * Ascii.h Functions
 */

/*
 * Utility
 */
size_t clcLftW(const size_t width) {
    return width % 2 == 0 ? width / 2 : width / 2 + 1;
}

size_t clcRgtW(const size_t width) {
    return width / 2;
}

string getBlnk(const size_t width, const bool ligtCel) {
    return string(width, ligtCel ? '#' : ' ');
}

string getBlnk(const size_t width, const char fillChr) {
    return string(width, fillChr);
}

void drwBlRw(const bool lghtCel) {
    cout << '|' << getBlnk(23, lghtCel);
}

void drClmRw(const char *content, const bool lghtCel) {
    static const size_t width{23};
    size_t remWdth{width - strlen(content) - 2};
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << '|' << getBlnk(lftWdth, lghtCel) << ' ' << content << ' ' << getBlnk(rgtWdth, lghtCel);
}

void drawNum(const char *content, const size_t width) {
    size_t remWdth{width - strlen(content) - 1};
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << getBlnk(lftWdth, false) << ' ' << content << ' ' << getBlnk(rgtWdth, false);
}

void drClmRw(const char *left, const char *right, const size_t inrWdth, const bool lghtCel, const char filChar) {
    static const size_t width{23};
    size_t remWdth{width - inrWdth - strlen(left) - strlen(right) - 2};
    size_t lftWdth{clcLftW(remWdth)};
    size_t rgtWdth{clcRgtW(remWdth)};

    // Print cell row
    cout << '|' << getBlnk(lftWdth, lghtCel) << ' ' << left << getBlnk(inrWdth, filChar) << right << ' ' << getBlnk(rgtWdth, lghtCel);
}

void drClmRw(const char *left, const char *right, const size_t inrWdth, const bool lghtCel, const PlyrClr &player, const char filChar) {
    if (player == PlyrClr::WHITE)
        drClmRw(left, right, inrWdth, lghtCel, '#');
    else {
        if (filChar == '\0')
            drClmRw(left, right, inrWdth, lghtCel, ' ');
        else
            drClmRw(left, right, inrWdth, lghtCel, filChar);
    }
}

void drASCII(const char *letter[], const size_t row) {
    if (row >= 3 && row <= 7)
        drawNum(letter[row - 3]);
    else
        cout << getBlnk(24, false);
}

/*
 * Letters
 * https://www.asciiart.eu/text-to-ascii-art
 */

void drawA(const size_t row) {
    static const char *LETTER[] = {"_", "/ \\", "/ _ \\", "/ ___ \\", "/_/   \\_\\"};
    drASCII(LETTER, row);
}

void drawB(const size_t row) {
    static const char *LETTER[] = {"____", "| __ )", "|  _ \\", "| |_) |", "|____/"};
    drASCII(LETTER, row);
}

void drawC(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |     ", "| |___  ", "\\____|"};
    drASCII(LETTER, row);
}

void drawD(const size_t row) {
    static const char *LETTER[] = {"____", "|  _ \\", "| | | |", "| |_| |", "|____/"};
    drASCII(LETTER, row);
}

void drawE(const size_t row) {
    static const char *LETTER[] = {"_____", "| ____|", "|  _| ", "| |___", "|_____|"};
    drASCII(LETTER, row);
}

void drawF(const size_t row) {
    static const char *LETTER[] = {"_____", "|  ___|", "| |_  ", "|  _| ", "|_|   "};
    drASCII(LETTER, row);
}

void drawG(const size_t row) {
    static const char *LETTER[] = {"____", "/ ___|", "| |  _  ", "| |_| |  ", "\\____|"};
    drASCII(LETTER, row);
}

void drawH(const size_t row) {
    static const char *LETTER[] = {"_   _", "| | | |", "| |_| |", "|  _  |", "|_| |_|"};
    drASCII(LETTER, row);
}

/*
 * Numbers
 */
void draw1(const size_t row) {
    static const char *NUMBER[] = {" _ ", "/ |", "| |", "| |", "|_|"};
    drASCII(NUMBER, row);
}

void draw2(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "|___ \\ ", "  __) |", " / __/ ", "|_____|"};
    drASCII(NUMBER, row);
}

void draw3(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___ / ", "  |_ \\ ", " ___) |", "|____/ "};
    drASCII(NUMBER, row);
}

void draw4(const size_t row) {
    static const char *NUMBER[] = {" _  _   ", "| || |  ", "| || |_ ", "|__   _|", "   |_|  "};
    drASCII(NUMBER, row);
}

void draw5(const size_t row) {
    static const char *NUMBER[] = {" ____  ", "| ___| ", "|___ \\ ", " ___) |", "|____/ "};
    drASCII(NUMBER, row);
}

void draw6(const size_t row) {
    static const char *NUMBER[] = {"  __   ", " / /_  ", "| '_ \\ ", "| (_) |", " \\___/ "};
    drASCII(NUMBER, row);
}

void draw7(const size_t row) {
    static const char *NUMBER[] = {" _____ ", "|___  |", "   / / ", "  / /  ", " /_/   "};
    drASCII(NUMBER, row);
}

void draw8(const size_t row) {
    static const char *NUMBER[] = {"  ___  ", " ( _ ) ", " / _ \\ ", "| (_) |", " \\___/ "};
    drASCII(NUMBER, row);
}

/*
 * Board.h Functions
 */

void drawBrd(const Board *const board) {
    Piece *curPce;
    bool lghtCel;

    // Draw Board Numbers
    cout << "\n\n" << board->black->name << "\n\n";
    for (size_t cellRow{3}; cellRow < 9; cellRow++) {
        for (size_t col{0}; col < board->getHrSz() - 1; col++) {
            switch (col) {
                case 1:
                    drawA(cellRow);
                    break;
                case 2:
                    drawB(cellRow);
                    break;
                case 3:
                    drawC(cellRow);
                    break;
                case 4:
                    drawD(cellRow);
                    break;
                case 5:
                    drawE(cellRow);
                    break;
                case 6:
                    drawF(cellRow);
                    break;
                case 7:
                    drawG(cellRow);
                    break;
                case 8:
                    drawH(cellRow);
                    break;
                default:
                    cout << getBlnk(24, false);
            }
        }
        cout << '\n';
    }

    for (size_t row{1}; row < board->getVtSz() - 1; row++) {
        // Draw top of cell
        cout << getBlnk(24, false);
        for (size_t col{1}; col < board->getHrSz() - 1; col++)
            cout << '+' << string(23, '-');
        cout << "+\n";
        for (size_t cellRow{0}; cellRow < 11; cellRow++) {
            for (size_t col{0}; col < board->getHrSz() - 1; col++) {
                if (col == 0) {
                    switch (row) {
                        case 1:
                            draw1(cellRow);
                            break;
                        case 2:
                            draw2(cellRow);
                            break;
                        case 3:
                            draw3(cellRow);
                            break;
                        case 4:
                            draw4(cellRow);
                            break;
                        case 5:
                            draw5(cellRow);
                            break;
                        case 6:
                            draw6(cellRow);
                            break;
                        case 7:
                            draw7(cellRow);
                            break;
                        case 8:
                            draw8(cellRow);
                            break;
                        default:
                            cout << getBlnk(24, false);
                    }
                } else {
                    curPce = board->getPce(row, col);
                    lghtCel = (col + row - 1) % 2 != 0;
                    if (!curPce->isEmpty())
                        curPce->drawPce(lghtCel, cellRow);
                    else
                        drwBlRw(lghtCel);
                }
            }
            cout << "|\n";
        }
    }
    // Draw bottom of board
    cout << getBlnk(24, false);
    for (size_t col{1}; col < board->getHrSz() - 1; col++)
        cout << '+' << string(23, '-');
    cout << "+\n\n" << board->white->name << "\n\n";
}

bool getOpt() {
    char opt;
    cin >> opt;
    opt = static_cast<char>(toupper(opt));
    if (opt == 'Y' || opt == 'N')
        return opt == 'Y';

    cout << "Invalid option, enter new option: ";
    return getOpt();
}

void clrScrn() {
    cout << "\033[H\033[2J";
}

/*
 * fileUtil.h Functions
 */
string getFPth(const string &comp1, const string &comp2) {
    string input{};
    cin >> input;
    // Make sure its just a filename, not a filepath
    if (input.find('.') == string::npos && input != comp1 && input != comp2) {
        cin.ignore();
        return input;
    }
    cout << "Invalid file, enter new filename: ";
    return getFPth(comp1, comp2);
}

void opnFile(fstream &file, const string &filePth, const bool newFile) {
    if (newFile)
        file.open(filePth, ios::binary | ios::in | ios::out | ios::trunc);
    else {
        file.open(filePth, ios::binary | ios::in | ios::out);
        if (!file.is_open()) {
            cout << "File does not exist. Creating new file.\n";
            file.open(filePth, ios::binary | ios::in | ios::out | ios::trunc);
        } else
            file.seekg(0, ios::end);
    }
}

char *recast(bool &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, bool &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, bool data) {
    file.write(recast(data), sizeof(data));
}

char *recast(PlyrClr &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, PlyrClr &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, PlyrClr data) {
    file.write(recast(data), sizeof(data));
}

char *recast(unsigned short &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, unsigned short &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, unsigned short data) {
    file.write(recast(data), sizeof(data));
}

char *recast(size_t &data) {
    return reinterpret_cast<char *>(&data);
}

void read(fstream &file, size_t &data) {
    file.read(recast(data), sizeof(data));
}

void write(fstream &file, size_t data) {
    file.write(recast(data), sizeof(data));
}

void read(fstream &file, string &data) {
    size_t nameLen{};
    read(file, nameLen);
    data.resize(nameLen);
    file.read(data.data(), nameLen * sizeof(data[0]));
}

void write(fstream &file, const string &data) {
    size_t nameLen{data.length()};
    write(file, nameLen);
    file.write(data.data(), nameLen * sizeof(data[0]));
}

/*
 * moveCalculations.h Functions
 */

void kingMov(const Board *const board, const bool tgtMode, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 0}, Coord{-1, 1}, Coord{0, -1}, Coord{0, 1}, Coord{1, -1}, Coord{1, 0}, Coord{1, 1}};
    Piece *initPce{board->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{initPos};
        curPos += offsets[i];

        if (!board->isOOB(curPos)) {
            Piece *tgtPce{board->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(false, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::KING)
                        data->push_back(&curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(board, initPce, &curPos))
                    data->push_back(&curPos);
            }
        }
    }
}

void lineMov(const Board *const board, const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Up, Down, Left, Right
    static const Coord offsets[] = {Coord{-1, 0}, Coord{1, 0}, Coord{0, -1}, Coord{0, 1}};
    Piece *initPce{board->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{walkPth(board, initPos, offsets[i].row(), offsets[i].col())};
        if (!tgtMode) {
            Array *path{calcPth(board, initPos, curPos)};
            data->push_back(path);
        }
        if (!board->isOOB(curPos)) {
            Piece *tgtPce{board->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::QUEEN || tgtPce->pceType() == PieceID::ROOK)
                        data->push_back(curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the target location
                if (vldPcMv(board, initPce, curPos))
                    data->push_back(curPos);
            }
        }
    }
}

void diagMov(const Board *const board, const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left, Top-Right, Bottom-Left, Bottom-Right
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}};
    Piece *initPce{board->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{walkPth(board, initPos, offsets[i].row(), offsets[i].col())};
        if (!tgtMode) {
            Array *path{calcPth(board, initPos, curPos)};
            data->push_back(path);
        }
        if (!board->isOOB(curPos)) {
            Piece *tgtPce{board->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::QUEEN || tgtPce->pceType() == PieceID::BISHOP)
                        data->push_back(curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(board, initPce, curPos))
                    data->push_back(curPos);
            }
        }
    }
}

void knitMov(const Board *const board, const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-2, -1}, Coord{-2, 1}, Coord{-1, 2}, {1, 2}, Coord{2, 1}, Coord{2, -1}, Coord{1, -2}, Coord{-1, -2}};
    Piece *initPce{board->getPce(initPos)};

    for (size_t i{0}; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        Coord curPos{initPos};
        curPos += offsets[i];

        if (!board->isOOB(curPos)) {
            Piece *tgtPce{board->getPce(curPos)};
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (tgtPce->pceType() == PieceID::KNIGHT)
                        data->push_back(&curPos);
                }
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(board, initPce, &curPos))
                    data->push_back(&curPos);
            }
        }
    }
}

void pawnMov(const Board *const board, const bool tgtMode, const bool intrpse, const Coord &initPos, Array *const data, const PlyrClr &player) {
    // {+-2, 0} offsets are calculated if the pawn has not moved yet
    // Order: (White) 2 Space Forward, 1 Space Forward, Diagonal Left, Diagonal Right, (Black) Diagonal Right, Diagonal Left, 1 Space Forward, 2 Space Forward
    static const Coord offsets[] = {Coord{-2, 0}, Coord{-1, 0}, Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}, Coord{1, 0}, Coord{2, 0}};
    const Piece *const initPce{board->getPce(initPos)};
    Coord curPos{};
    size_t start;
    size_t end;

    // tgtMode does not need to account for forward (one or two space) because pawns cannot capture forward and cannot move forward to a space if there is a piece occupying that space
    // interpose mode does not need to account for diagonals because pawns cannot move diagonally if there is no space to capture
    if (tgtMode) {
        if (intrpse) {
            start = player == PlyrClr::WHITE ? 6 : 0;
            end = player == PlyrClr::WHITE ? 8 : 2;
        } else {
            start = player == PlyrClr::WHITE ? 2 : 4;
            end = player == PlyrClr::WHITE ? 4 : 6;
        }

        for (size_t i{start}; i < end; i++) {
            curPos = initPos;
            curPos += offsets[i];

            if (!board->isOOB(curPos)) {
                Piece *tgtPce{board->getPce(curPos)};
                if (tgtChk(intrpse, initPce, tgtPce, player)) {
                    if (intrpse) {
                        if (i == 0 || i == 8) {
                            if (tgtPce->isFstMv() && tgtPce->pceType() == PieceID::PAWN)
                                data->push_back(&curPos);
                        } else {
                            if (tgtPce->pceType() == PieceID::PAWN)
                                data->push_back(&curPos);
                        }
                    } else {
                        if (tgtPce->pceType() == PieceID::PAWN)
                            data->push_back(&curPos);
                    }
                }
            }
        }
    } else {
        // Not in target mode: checking if the piece can move to the final position
        start = initPce->whosPce() == PlyrClr::WHITE ? (initPce->isFstMv() ? 0 : 1) : 4;
        end = initPce->whosPce() == PlyrClr::WHITE ? 4 : (initPce->isFstMv() ? 8 : 7);
        size_t diagSta = initPce->whosPce() == PlyrClr::WHITE ? 2 : 4;
        size_t strStrt = initPce->whosPce() == PlyrClr::WHITE ? start : 6;
        size_t strEnd = initPce->whosPce() == PlyrClr::WHITE ? 2 : end;
        for (size_t i{start}; i < end; i++) {
            curPos = initPos;
            curPos += offsets[i];
            if (vldPcMv(board, board->getPce(initPos), &curPos)) {
                // If checking diagonals
                if (i >= diagSta && i < diagSta + 2) {
                    if (!board->getPce(curPos)->isEmpty() && board->getPce(curPos)->whosPce() != initPce->whosPce())
                        data->push_back(&curPos);
                } else if (i >= strStrt && i < strEnd) {
                    // If checking straight line paths
                    if (board->getPce(curPos)->isEmpty())
                        data->push_back(&curPos);
                } else
                // Normal Checks
                    data->push_back(&curPos);
            }
        }
    }
}

void castle(const Board *const board, const Coord &initPos, Array *const data) {
    static const Coord offsets[] = {Coord{8, 1}, Coord{8, 3}, Coord{8, 8}, Coord{8, 7}, Coord{1, 1}, Coord{1, 3}, Coord{1, 8}, Coord{1, 7}};
    Piece *initPce{board->getPce(initPos)};

    if (initPce->pceType() == PieceID::KING && initPce->isFstMv()) {
        size_t start = initPce->whosPce() == PlyrClr::WHITE ? 0 : 4;
        size_t end = initPce->whosPce() == PlyrClr::WHITE ? 4 : 8;
        for (size_t i{start}; i < end; i += 2) {
            Piece *offPce{board->getPce(offsets[i])};
            if (offPce->pceType() == PieceID::ROOK && offPce->isFstMv() && sfeSpce(board, &offsets[i + 1], initPce->whosPce()) && unObPth(board, initPos, &offsets[i]))
                data->push_back(&offsets[i + 1]);
        }
    }
}

bool pceIntr(const Board *const board, const Coord &kingPos, const Coord &enmyPos, Array *const pceLoc, Array *const toWhere, const PlyrClr &player) {
    //If the positions are the same
    if (kingPos == enmyPos)
        return false;

    // Checks if a valid path exists between the two points
    if (!unObPth(board, kingPos, enmyPos))
        return false;

    Array *path{calcPth(board, kingPos, enmyPos)};
    for (size_t i{0}; i < path->size(); i++) {
        size_t initSze{pceLoc->size()};
        lineMov(board, true, true, (*path)[i], pceLoc, player);
        diagMov(board, true, true, (*path)[i], pceLoc, player);
        pawnMov(board, true, true, (*path)[i], pceLoc, player);
        size_t fnlSize{pceLoc->size()};

        // Interposing pieces were found
        if (fnlSize > initSze)
            for (size_t j{0}; j < fnlSize - initSze; j++)
                toWhere->push_back((*path)[i]);
    }

    return !pceLoc->empty();
}

bool sfeSpce(const Board *const board, const Coord &tgtPos, const bool ipseMde, Array *const data, const PlyrClr &player) {
    kingMov(board, true, tgtPos, data, player);
    lineMov(board, true, ipseMde, tgtPos, data, player);
    diagMov(board, true, ipseMde, tgtPos, data, player);
    knitMov(board, true, ipseMde, tgtPos, data, player);
    pawnMov(board, true, ipseMde, tgtPos, data, player);

    return data->empty();
}

bool sfeSpce(const Board *const board, const Coord &tgtPos, const PlyrClr &player) {
    Array *posData = new Array;
    bool isSafe{sfeSpce(board, tgtPos, false, posData, player)};
    return isSafe;
}

Array *sfeMves(const Board *const board, const Coord &kingPos, Array *const whoChk) {
    Array *vldMves = new Array;
    Piece *kingPce{board->getPce(kingPos)};

    // Determines the locations of the pieces that are putting the king in check
    sfeSpce(board, kingPos, false, whoChk, kingPce->whosPce());

    // Determine which spaces the king can move to, not yet accounting for spaces where the king would still be in check
    kingMov(board, false, kingPos, vldMves);

    // Eliminate surrounding spaces the king cannot move to, accounting for ones where the king would still be in check
    if (!vldMves->empty()) {
        for (size_t i{vldMves->size() - 1}; i > 0; i--)
            if (!sfeSpce(board, (*vldMves)[i], kingPce->whosPce()))
                vldMves->remove(i);
        if (!sfeSpce(board, (*vldMves)[0], kingPce->whosPce()))
            vldMves->remove(0);
    }
    return vldMves;
}

Array *sfeMves(const Board *const board, const Coord &kingPos) {
    Array *whoChk = new Array;
    Array *sfePos{sfeMves(board, kingPos, whoChk)};
    return sfePos;
}

bool stlmte(const Board *const board, const PlyrClr &player) {
    Coord curCord;
    Array *vldMves = new Array;
    Piece *curPce;
    for (size_t row{1}; row < board->getVtSz() - 1; row++) {
        for (size_t col{1}; col < board->getHrSz() - 1; col++) {
            curCord = Coord(row, col);
            curPce = board->getPce(curCord);
            if (curPce->whosPce() == player) {
                switch (curPce->pceType()) {
                    case PieceID::KING:
                        vldMves = sfeMves(board, &curCord);
                        break;
                    case PieceID::QUEEN:
                        lineMov(board, false, false, &curCord, vldMves);
                        diagMov(board, false, false, &curCord, vldMves);
                        break;
                    case PieceID::ROOK:
                        lineMov(board, false, false, &curCord, vldMves);
                        break;
                    case PieceID::BISHOP:
                        diagMov(board, false, false, &curCord, vldMves);
                        break;
                    case PieceID::KNIGHT:
                        knitMov(board, false, false, &curCord, vldMves);
                        break;
                    case PieceID::PAWN:
                        pawnMov(board, false, false, &curCord, vldMves);
                        break;
                }
                if (!vldMves->empty())
                    return false;
            }
        }
    }
    return true;
}

Array *calcPth(const Board *const board, const Coord &initPos, const Coord &tgtPos, const bool incBnds) {
    Array *path = new Array;

    if (initPos != tgtPos) {
        Coord start;
        Coord end;

        Coord incAmt;
        Piece *curPce;
        Coord curPos;

        if (abs(initPos.row() - tgtPos.row()) == abs(initPos.col() - tgtPos.col())) {
            // Diagonal Path
            start = initPos.row() > tgtPos.row() ? tgtPos : initPos;
            end = initPos.row() > tgtPos.row() ? initPos : tgtPos;
            incAmt = start.row() < end.row() && start.col() > end.col() ? Coord(1, -1) : Coord(1, 1);
        } else if (initPos.row() == tgtPos.row()) {
            // Horizontal Path
            start = initPos <= tgtPos ? initPos : tgtPos;
            end = initPos <= tgtPos ? tgtPos : initPos;
            incAmt = Coord(0, 1);
        } else if (initPos.col() == tgtPos.col()) {
            // Vertical Path
            start = initPos <= tgtPos ? initPos : tgtPos;
            end = initPos <= tgtPos ? tgtPos : initPos;
            incAmt = Coord(1, 0);
        }
        if (incAmt.row() != CHAR_MIN) {
            if (incBnds && !board->isOOB(start))
                path->push_back(start);

            curPos = start;
            curPos += incAmt;
            curPce = board->getPce(curPos);
            while (!board->isOOB(curPos) && curPos != end && curPce->isEmpty()) {
                path->push_back(&curPos);
                curPos += incAmt;
                curPce = board->getPce(curPos);
            }
            if (incBnds && !board->isOOB(end))
                path->push_back(end);
        }
    }
    return path;
}


Coord walkPth(const Board *const board, const Coord &initPos, const char rowOfst, const char colOfst) {
    Coord curPos{initPos};
    Piece *tgtPce;

    do {
        curPos += Coord{rowOfst, colOfst};
        tgtPce = board->getPce(curPos);
    } while (!board->isOOB(curPos) && tgtPce->isEmpty());

    return curPos;
}


bool unObPth(const Board *const board, const Coord &initPos, const Coord &tgtPos) {
    if (initPos == tgtPos)
        return true;

    Coord start;
    Coord end;

    if (abs(initPos.row() - tgtPos.row()) == abs(initPos.col() - tgtPos.col())) {
        // Diagonal Path
        start = initPos.row() > tgtPos.row() ? tgtPos : initPos;
        end = initPos.row() > tgtPos.row() ? initPos : tgtPos;
    } else {
        // Vertical/Horizontal Path
        // Vertical/Horizontal Path
        start = initPos <= tgtPos ? initPos : tgtPos;
        end = initPos <= tgtPos ? tgtPos : initPos;
    }

    Array *path{calcPth(board, initPos, tgtPos, true)};
    bool uobsPth{false};

    if (!path->empty())
        uobsPth = (*path)[0] == start && (*path)[path->size() - 1] == end;
    return uobsPth;
}

bool vldMove(const Coord &target, const Array *const vldMves) {
    for (size_t i{0}; i < vldMves->size(); i++)
        if ((*vldMves)[i] == target)
            return true;
    return false;
}

bool vldPcMv(const Board *const board, const Piece *const init, const Coord &curPos) {
    Piece *tgt{board->getPce(curPos)};
    return !board->isOOB(curPos) && (tgt->isEmpty() || tgt->whosPce() != init->whosPce());
}

bool tgtChk(const bool intrpse, const Piece *const init, const Piece *const tgt, const PlyrClr &player) {
    /*
     * For interpose mode, three criteria must be met
     * 1. The target space must not be empty
     * 2. The piece at the target space must be the player's piece
     * 3. The initial position must be empty
     */

    /*
     * For target mode, these criteria must be met
     * 1. The target space must not be empty
     * 2. The target space must be an enemy piece
     */
    if (intrpse)
        return !tgt->isEmpty() && init->isEmpty() && tgt->whosPce() == player;
    return !tgt->isEmpty() && tgt->whosPce() != player;
}

/*
 * Player.h Functions
 */
Player *newPlyr(fstream &file, const bool frmFile, const size_t plrNum) {
    Player *player = new Player;
    if (frmFile) {
        file.seekp(0, ios::beg);
        read(file, player->nWins);
        read(file, player->nLoss);
        read(file, player->name);
    } else {
        bool vldInpt;
        player->nWins = 0;
        player->nLoss = 0;
        cout << "Player " << plrNum << ", enter your name (a-z, A-Z, and space only): ";
        getline(cin, player->name);
        do {
            vldInpt = true;
            for (size_t i{0}; i < player->name.length(); i++)
                if (!(toupper(player->name[i]) >= 65 && toupper(player->name[i]) <= 90) && player->name[i] != 32)
                    vldInpt = false;

            if (!vldInpt) {
                cout << "Invalid name, enter new name: ";
                getline(cin, player->name);
            }
        } while (!vldInpt);
    }
    return player;
}

void toFile(fstream &file, Player *player) {
    file.seekp(0, ios::beg);
    write(file, player->nWins);
    write(file, player->nLoss);
    write(file, player->name);
}

void ptPlrSt(const Player *const plyr1, const Player *const plyr2) {
    cout << "\n\n";
    cout << plyr1->name << "'s Stats: \n";
    cout << "# Wins: " << plyr1->nWins << '\n';
    cout << "# Losses: " << plyr1->nLoss << '\n';

    cout << plyr2->name << "'s Stats: \n";
    cout << "# Wins: " << plyr2->nWins << '\n';
    cout << "# Losses: " << plyr2->nLoss << '\n';
    cout << "\n\n";
}

void dealloc(Player *player) {
    if (player != nullptr)
        delete player;
    player = nullptr;
}
