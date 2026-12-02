/*
 * File:   Board.cpp
 * Author: Anthony Morales
 * Created on November 25, 2026, 4:30 PM
 * Purpose: Board Class Implementation
 */

#include "Board.h"

/*
 * Utility Allocator/Deallocator Functions
 */
Piece ***Board::alocNul() {
    Piece ***pceArry = new Piece **[VERTSZE];
    for (size_t row{0}; row < VERTSZE; row++) {
        pceArry[row] = new Piece *[HORZNSZ];
        for (size_t col{0}; col < HORZNSZ; col++)
            pceArry[row][col] = nullptr;
    }

    return pceArry;
}

Piece ***Board::alocEmp(Piece ***pceArry) {
    if (pceArry == nullptr)
        pceArry = this->alocNul();

    for (size_t row{0}; row < VERTSZE; row++)
        for (size_t col{0}; col < HORZNSZ; col++)
            if (pceArry[row][col] == nullptr)
                pceArry[row][col] = new Piece{};

    return pceArry;
}

void Board::dealloc(Piece ***pceArry) {
    for (size_t row{0}; row < VERTSZE; row++) {
        for (size_t col{0}; col < HORZNSZ; col++)
            delete pceArry[row][col];
        delete []pceArry[row];
    }
    delete []pceArry;
}

Piece ***Board::alocPce() {
    // Allocate memory for board array
    Piece ***pceArry = alocNul();

    /*
     *  Pawn Initialization
     */
    for (size_t col{1}; col < 9; col++) {
        pceArry[2][col] = new Piece(PlyrClr::BLACK, PieceID::PAWN);
        pceArry[7][col] = new Piece(PlyrClr::WHITE, PieceID::PAWN);
    }

    /*
    *  King Initialization
    */
    pceArry[1][5] = new Piece(PlyrClr::BLACK, PieceID::KING);
    pceArry[8][5] = new Piece(PlyrClr::WHITE, PieceID::KING);

    /*
    *  Queen Initialization
    */
    pceArry[1][4] = new Piece(PlyrClr::BLACK, PieceID::QUEEN);
    pceArry[8][4] = new Piece(PlyrClr::WHITE, PieceID::QUEEN);

    /*
    *  Rook Initialization
    */
    pceArry[1][1] = new Piece(PlyrClr::BLACK, PieceID::ROOK);
    pceArry[1][8] = new Piece(PlyrClr::BLACK, PieceID::ROOK);

    pceArry[8][1] = new Piece(PlyrClr::WHITE, PieceID::ROOK);
    pceArry[8][8] = new Piece(PlyrClr::WHITE, PieceID::ROOK);

    /*
    *  Bishop Initialization
    */
    pceArry[1][3] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);
    pceArry[1][6] = new Piece(PlyrClr::BLACK, PieceID::BISHOP);

    pceArry[8][3] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);
    pceArry[8][6] = new Piece(PlyrClr::WHITE, PieceID::BISHOP);


    /*
    *  Knight Initialization
    */
    pceArry[1][2] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);
    pceArry[1][7] = new Piece(PlyrClr::BLACK, PieceID::KNIGHT);

    pceArry[8][2] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);
    pceArry[8][7] = new Piece(PlyrClr::WHITE, PieceID::KNIGHT);

    // Allocate remaining blank spaces with empty pieces
    this->alocEmp(pceArry);

    return pceArry;
}

Player *Board::getPlyr(const PlyrClr who) const {
    if (who == PlyrClr::WHITE)
        return this->white;
    return this->black;
}

Coord Board::gtKngPs(const PlyrClr who) const {
    if (who == PlyrClr::WHITE)
        return this->wKngPos;
    return this->bKngPos;
}

void Board::stKngPs(const PlyrClr who, const Coord &newPos) {
    if (who == PlyrClr::WHITE)
        this->wKngPos = newPos;
    else
        this->bKngPos = newPos;
}

fstream &operator<<(fstream &file, Board *const board) {
    // Save Game Data
    file.seekp(0, ios::beg);
    write(file, board->whoTurn);
    write(file, board->check);
    write(file, board->chkmte);
    write(file, board->surndr);
    write(file, board->stlemte);
    write(file, board->deadPos);

    for (size_t row{0}; row < Board::VERTSZE; row++)
        for (size_t col{0}; col < Board::HORZNSZ; col++)
            file << board->board[row][col];

    file << board->wKngPos;
    file << board->bKngPos;

    return file;
}

fstream &operator>>(fstream &file, Board *const board) {
    // Load Game Data
    file.seekg(0, ios::beg);

    board->whoTurn = PlyrClr::WHITE;
    board->check = PlyrClr::NONE;
    board->chkmte = PlyrClr::NONE;
    board->surndr = PlyrClr::NONE;
    board->exitGme = PlyrClr::NONE;
    board->stlemte = false;
    board->deadPos = false;

    read(file, board->whoTurn);
    read(file, board->check);
    read(file, board->chkmte);
    read(file, board->surndr);
    read(file, board->stlemte);
    read(file, board->deadPos);
    board->board = board->alocEmp();

    for (size_t row{0}; row < Board::VERTSZE; row++) {
        board->board[row] = new Piece *[Board::HORZNSZ];
        for (size_t col{0}; col < Board::HORZNSZ; col++)
            file >> board->board[row][col];
    }

    file >> board->wKngPos;
    file >> board->bKngPos;

    return file;
}

void Board::rstBrd() {
    dealloc(this->board);
    delete []this->board;
    this->board = this->alocPce();

    this->wKngPos = Coord{8, 5};
    this->bKngPos = Coord{1, 5};

    this->whoTurn = PlyrClr::WHITE;
    this->check = PlyrClr::NONE;
    this->chkmte = PlyrClr::NONE;
    this->surndr = PlyrClr::NONE;
    this->exitGme = PlyrClr::NONE;
    this->stlemte = false;
    this->deadPos = false;
}

void Board::mvePce(const Coord &a, const Coord &b) {
    Piece *pceA{getPce(a)};
    Piece *pceB{getPce(b)};
    Piece *tmp{pceA};

    if (!pceB->isEmpty()) {
        if (pceA->whosPce() == PlyrClr::WHITE)
            cout << this->white->getName() << " has captured " << this->black->getName() << "'s " << this->getName(b) << "!\n";
        else
            cout << this->black->getName() << " has captured " << this->white->getName() << "'s " << this->getName(b) << "!\n";

        delete this->board[b.getRow()][b.getCol()];
        this->board[b.getRow()][b.getCol()] = new Piece{};
        pceB = getPce(b);
    }

    this->board[a.getRow()][a.getCol()] = pceB;
    this->board[b.getRow()][b.getCol()] = tmp;
}

const char *Board::getName(const size_t row, const size_t col, const bool captlze) const {
    static const char *PCENME_U[7] = {"N/A", "King", "Queen", "Rook", "Bishop", "Knight", "Pawn"};
    static const char *PCENME_L[7] = {"N/A", "king", "queen", "rook", "bishop", "knight", "pawn"};
    if (captlze)
        return PCENME_U[static_cast<size_t>(this->getPce(row, col)->pceType())];
    return PCENME_L[static_cast<size_t>(this->getPce(row, col)->pceType())];
}

void Board::chkDPos() {
    // Condition 1: Checks if only kings, bishops and knights remain
    for (size_t row{1}; row < VERTSZE - 1; row++) {
        for (size_t col{1}; col < HORZNSZ - 1; col++) {
            Piece *curPce{this->getPce(row, col)};
            if (curPce->pceType() != PieceID::KING && curPce->pceType() != PieceID::BISHOP && curPce->pceType() != PieceID::KNIGHT) {
                this->deadPos = false;
                return;
            }
        }
    }

    this->deadPos = true;
}

bool Board::isOOB(const Coord &coord) const {
    return isOOB(coord.getRow(), coord.getCol());
}

bool Board::isOOB(const size_t row, const size_t col) const {
    return row < 1 || row > 8 || col < 1 || col > 8;
}

Board::~Board() {
    dealloc(this->board);
    delete []this->board;

    delete this->white;
    delete this->black;
}


/*
 * Move Calculation Functions
 */

/*
 * Generic move calculation functions that can be specialized by other functions
 */
// Used to calculate moves that have a path
Array Board::pthMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player, const PieceID pceType[2], const Coord offsets[], const size_t nOffset) {
    Array data{};
    Piece *initPce{this->getPce(initPos)};
    Coord fnlPos;
    Piece *tgtPce;

    for (size_t i{0}; i < nOffset; i++) {
        fnlPos = walkPth(initPos, offsets[i].getRow(), offsets[i].getCol());
        if (!tgtMode)
            data.push_back(calcPth(initPos, fnlPos));

        if (!this->isOOB(fnlPos)) {
            tgtPce = this->getPce(fnlPos);
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player) && (tgtPce->pceType() == pceType[0] || tgtPce->pceType() == pceType[1]))
                    data.push_back(fnlPos);
            } else {
                // Not in target mode: checking if the piece can move to the target location
                if (vldPcMv(initPce, fnlPos))
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

// Used to calculate moves that have a specific set of moves
Array Board::specMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player, const PieceID pceType, const Coord offsets[], const size_t nOffset) {
    Array data{};
    Piece *initPce{this->getPce(initPos)};
    Piece *tgtPce;
    Coord fnlPos;

    for (size_t i{0}; i < nOffset; i++) {
        fnlPos = initPos + offsets[i];

        if (!this->isOOB(fnlPos)) {
            tgtPce = this->getPce(fnlPos);
            if (tgtMode) {
                if (tgtChk(intrpse, initPce, tgtPce, player) && tgtPce->pceType() == pceType)
                    data.push_back(fnlPos);
            } else {
                // Not in target mode: checking if the piece can move to the final position
                if (vldPcMv(initPce, fnlPos))
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

Array Board::kingMov(const bool tgtMode, const Coord &initPos, const PlyrClr player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 0}, Coord{-1, 1}, Coord{0, -1}, Coord{0, 1}, Coord{1, -1}, Coord{1, 0}, Coord{1, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};

    return this->specMov(tgtMode, false, initPos, player, PieceID::KING, offsets, nOffset);
}

Array Board::knitMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player) {
    // Order: Top-Left (clockwise)
    static const Coord offsets[] = {Coord{-2, -1}, Coord{-2, 1}, Coord{-1, 2}, {1, 2}, Coord{2, 1}, Coord{2, -1}, Coord{1, -2}, Coord{-1, -2}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};

    return this->specMov(tgtMode, intrpse, initPos, player, PieceID::KNIGHT, offsets, nOffset);
}

Array Board::lineMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player) {
    // Order: Up, Down, Left, Right
    static const Coord offsets[] = {Coord{-1, 0}, Coord{1, 0}, Coord{0, -1}, Coord{0, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};
    static const PieceID toCheck[] = {PieceID::QUEEN, PieceID::ROOK};

    return this->pthMov(tgtMode, intrpse, initPos, player, toCheck, offsets, nOffset);
}

Array Board::diagMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player) {
    // Order: Top-Left, Top-Right, Bottom-Left, Bottom-Right
    static const Coord offsets[] = {Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}};
    static const size_t nOffset{sizeof(offsets) / sizeof(offsets[0])};
    static const PieceID toCheck[] = {PieceID::QUEEN, PieceID::BISHOP};

    return this->pthMov(tgtMode, intrpse, initPos, player, toCheck, offsets, nOffset);
}

Array Board::pawnMov(const bool tgtMode, const bool intrpse, const Coord &initPos, const PlyrClr player) {
    // {+-2, 0} offsets are calculated if the pawn has not moved yet
    // Order: (White) 2 Space Forward, 1 Space Forward, Diagonal Left, Diagonal Right, (Black) Diagonal Right, Diagonal Left, 1 Space Forward, 2 Space Forward
    static const Coord offsets[] = {Coord{-2, 0}, Coord{-1, 0}, Coord{-1, -1}, Coord{-1, 1}, Coord{1, -1}, Coord{1, 1}, Coord{1, 0}, Coord{2, 0}};
    const Piece *const initPce{this->getPce(initPos)};

    Array data;
    Coord fnlPos;
    Piece *tgtPce;
    size_t start;
    size_t end;
    bool isWhte;

    // tgtMode does not need to account for forward (one or two space) because pawns cannot capture forward and cannot move forward to a space if there is a piece occupying that space
    // interpose mode does not need to account for diagonals because pawns cannot move diagonally if there is no space to capture
    if (tgtMode) {
        isWhte = player == PlyrClr::WHITE;
        start = isWhte ? (intrpse ? 6 : 2) : (intrpse ? 0 : 4);
        end = isWhte ? (intrpse ? 8 : 4) : (intrpse ? 2 : 6);

        for (size_t i{start}; i < end; i++) {
            fnlPos = initPos + offsets[i];

            if (!this->isOOB(fnlPos)) {
                tgtPce = this->getPce(fnlPos);
                if (tgtChk(intrpse, initPce, tgtPce, player) && tgtPce->pceType() == PieceID::PAWN) {
                    if (intrpse) {
                        if (i == 0 || i == 8) {
                            if (tgtPce->isFstMv())
                                data.push_back(fnlPos);
                        } else
                            data.push_back(fnlPos);
                    } else
                        data.push_back(fnlPos);
                }
            }
        }
    } else {
        isWhte = initPce->whosPce() == PlyrClr::WHITE;
        // Not in target mode: checking if the piece can move to the final position
        start = isWhte ? (initPce->isFstMv() ? 0 : 1) : 4;
        end = isWhte ? 4 : (initPce->isFstMv() ? 8 : 7);
        size_t diagSta = isWhte ? 2 : 4;
        size_t strStrt = isWhte ? start : 6;
        size_t strEnd = isWhte ? 2 : end;

        for (size_t i{start}; i < end; i++) {
            fnlPos = initPos + offsets[i];
            if (vldPcMv(initPce, fnlPos)) {
                tgtPce = this->getPce(fnlPos);
                // If checking diagonals
                if (i >= diagSta && i < diagSta + 2) {
                    if (!tgtPce->isEmpty() && tgtPce->whosPce() != initPce->whosPce())
                        data.push_back(fnlPos);
                } else if (i >= strStrt && i < strEnd) {
                    // If checking straight line paths
                    if (tgtPce->isEmpty())
                        data.push_back(fnlPos);
                } else
                // Normal Checks
                    data.push_back(fnlPos);
            }
        }
    }
    return data;
}

void Board::castle(const Coord &initPos, Array *const data) {
    static const Coord offsets[] = {Coord{8, 1}, Coord{8, 3}, Coord{8, 8}, Coord{8, 7}, Coord{1, 1}, Coord{1, 3}, Coord{1, 8}, Coord{1, 7}};
    Piece *initPce{this->getPce(initPos)};
    Piece *tgtPce;
    size_t start;
    size_t end;


    if (initPce->pceType() == PieceID::KING && initPce->isFstMv()) {
        start = initPce->whosPce() == PlyrClr::WHITE ? 0 : 4;
        end = initPce->whosPce() == PlyrClr::WHITE ? 4 : 8;
        for (size_t i{start}; i < end; i += 2) {
            tgtPce = this->getPce(offsets[i]);
            if (tgtPce->pceType() == PieceID::ROOK && tgtPce->isFstMv() && sfeSpce(offsets[i + 1], initPce->whosPce()) && unObPth(initPos, offsets[i]))
                data->push_back(&offsets[i + 1]);
        }
    }
}

bool Board::pceIntr(const Coord &kingPos, const Coord &enmyPos, Array *const pceLoc, Array *const toWhere, const PlyrClr &player) {
    //If the positions are the same
    if (kingPos == enmyPos)
        return false;

    // Checks if a valid path exists between the two points
    if (!unObPth(kingPos, enmyPos))
        return false;

    Array *path{calcPth(kingPos, enmyPos)};
    for (size_t i{0}; i < path->size(); i++) {
        size_t initSze{pceLoc->size()};
        pceLoc->push_back(lineMov(true, true, *(*path)[i], player));
        pceLoc->push_back(diagMov(true, true, *(*path)[i], player));
        pceLoc->push_back(pawnMov(true, true, *(*path)[i], player));

        // Interposing pieces were found
        if (pceLoc->size() > initSze)
            for (size_t j{0}; j < pceLoc->size() - initSze; j++)
                toWhere->push_back((*path)[i]);
    }

    return !pceLoc->empty();
}

bool Board::sfeSpce(const Coord &tgtPos, const bool ipseMde, Array *const data, const PlyrClr &player) {
    data->push_back(kingMov(true, tgtPos, player));
    data->push_back(lineMov(true, ipseMde, tgtPos, player));
    data->push_back(diagMov(true, ipseMde, tgtPos, player));
    data->push_back(knitMov(true, ipseMde, tgtPos, player));
    data->push_back(pawnMov(true, ipseMde, tgtPos, player));

    return data->empty();
}

bool Board::sfeSpce(const Coord &tgtPos, const PlyrClr &player) {
    Array posData;
    return sfeSpce(tgtPos, false, &posData, player);
}

Array *Board::sfeMves(const Coord &kingPos, Array *const whoChk) {
    Array vldMves;
    Piece *kingPce{this->getPce(kingPos)};

    // Determines the locations of the pieces that are putting the king in check
    sfeSpce(kingPos, false, whoChk, kingPce->whosPce());

    // Determine which spaces the king can move to, not yet accounting for spaces where the king would still be in check
    vldMves.push_back(kingMov(false, kingPos));

    // Eliminate surrounding spaces the king cannot move to, accounting for ones where the king would still be in check
    if (!vldMves.empty()) {
        for (size_t i{vldMves.size() - 1}; i > 0; i--)
            if (!sfeSpce(*vldMves[i], kingPce->whosPce()))
                vldMves.remove(i);
        if (!sfeSpce(*vldMves[0], kingPce->whosPce()))
            vldMves.remove(0);
    }
    return &vldMves;
}

Array *Board::sfeMves(const Coord &kingPos) {
    Array whoChk;
    return sfeMves(kingPos, &whoChk);
}

void Board::chkStlm() {
    Coord curCord;
    Array vldMves;
    Piece *curPce;

    for (size_t row{1}; row < this->getVtSz() - 1; row++) {
        for (size_t col{1}; col < this->getHrSz() - 1; col++) {
            curCord = Coord{static_cast<char>(row), static_cast<char>(col)};
            curPce = this->getPce(curCord);
            if (curPce->whosPce() == this->whoTurn) {
                switch (curPce->pceType()) {
                    case PieceID::KING:
                        vldMves = sfeMves(curCord);
                        break;
                    case PieceID::QUEEN:
                        vldMves.push_back(lineMov(false, false, curCord));
                        vldMves.push_back(diagMov(false, false, curCord));
                        break;
                    case PieceID::ROOK:
                        vldMves.push_back(lineMov(false, false, curCord));
                        break;
                    case PieceID::BISHOP:
                        vldMves.push_back(diagMov(false, false, curCord));
                        break;
                    case PieceID::KNIGHT:
                        vldMves.push_back(knitMov(false, false, curCord));
                        break;
                    case PieceID::PAWN:
                        vldMves.push_back(pawnMov(false, false, curCord));
                        break;
                }
                if (!vldMves.empty()) {
                    this->stlemte = false;
                    return;
                }
            }
        }
    }
    this->stlemte = true;
}

Array *Board::calcPth(const Coord &initPos, const Coord &tgtPos, const bool incBnds) {
    Array path;

    if (initPos != tgtPos) {
        Coord start;
        Coord end;

        Coord incAmt;
        Coord curPos;

        if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol())) {
            // Diagonal Path
            start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos;
            end = start == tgtPos ? initPos : tgtPos;
            incAmt = start.getRow() < end.getRow() && start.getCol() > end.getCol() ? Coord{1, -1} : Coord{1, 1};
        } else if (initPos.getRow() == tgtPos.getRow()) {
            // Horizontal Path
            start = initPos.getCol() <= tgtPos.getCol() ? initPos : tgtPos;
            end = start == initPos ? tgtPos : initPos;
            incAmt = Coord{0, 1};
        } else if (initPos.getCol() == tgtPos.getCol()) {
            // Vertical Path
            start = initPos.getRow() <= tgtPos.getRow() ? initPos : tgtPos;
            end = start == initPos ? tgtPos : initPos;
            incAmt = Coord{1, 0};
        }
        if (incAmt.getRow() != CHAR_MIN) {
            if (incBnds && !this->isOOB(start))
                path.push_back(start);

            curPos = start + incAmt;

            while (!this->isOOB(curPos) && curPos != end && this->getPce(curPos)->isEmpty()) {
                path.push_back(curPos);
                curPos += incAmt;
            }

            if (incBnds && !this->isOOB(end))
                path.push_back(end);
        }
    }
    return &path;
}

Coord Board::walkPth(const Coord &initPos, const char rowOfst, const char colOfst) {
    Coord curPos{initPos};

    do {
        curPos += Coord{rowOfst, colOfst};
    } while (!this->isOOB(curPos) && this->getPce(curPos)->isEmpty());

    return curPos;
}


bool Board::unObPth(const Coord &initPos, const Coord &tgtPos) {
    if (initPos == tgtPos)
        return true;

    Coord start;
    Coord end;

    if (abs(initPos.getRow() - tgtPos.getRow()) == abs(initPos.getCol() - tgtPos.getCol()))
        start = initPos.getRow() > tgtPos.getRow() ? tgtPos : initPos; // Diagonal Path
    else
        start = initPos.getRow() <= tgtPos.getRow() && initPos.getCol() <= tgtPos.getCol() ? initPos : tgtPos; // Vertical/Horizontal Path
    end = start == initPos ? tgtPos : initPos;

    Array path{calcPth(initPos, tgtPos, true)};
    if (!path.empty())
        return *path.start() == start && *path.end() == end;
    return false;
}

bool Board::vldMove(const Coord &target, const Array *const vldMves) {
    for (size_t i{0}; i < vldMves->size(); i++)
        if (*(*vldMves)[i] == target)
            return true;
    return false;
}

bool Board::vldPcMv(const Piece *const init, const Coord &curPos) {
    Piece *tgt{this->getPce(curPos)};
    return !this->isOOB(curPos) && (tgt->isEmpty() || tgt->whosPce() != init->whosPce());
}

bool Board::tgtChk(const bool intrpse, const Piece *const init, const Piece *const tgt, const PlyrClr &player) {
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
