//
// Created by Sven Hockers on 30/09/2025.
//

#pragma once

#ifndef ZERGCHESS_BITBOARDS_H
#define ZERGCHESS_BITBOARDS_H

#include <cstdint>
#include <string_view>
#include "core/headers/baseTypes.h"
#include "core/headers/gameState.h"

namespace MoveGen {

using Core::BitBoard;

inline int getSquareIndex(int pRow, int pCol) { return pRow * Core::GameState::BOARD_COLS + pCol; }
inline BitBoard bbOf(int pSquareIndex) { return BitBoard(1) << pSquareIndex; }
inline int getRow(int pSquareIndex) { return pSquareIndex / Core::GameState::BOARD_COLS; }
inline int getCol(int pSquareIndex) { return pSquareIndex % Core::GameState::BOARD_COLS; }

// Bit operations
// Pops and returns index of least-significant bit from pBitboard
inline int popLsbIndex(BitBoard &pBitboard) {
    BitBoard lsb = pBitboard & (~pBitboard + 1);
#ifdef _MSC_VER
    unsigned long idx;
    _BitScanForward64(&idx, lsb);
    int result = (int)idx;
#else
    int result = (int)__builtin_ctzll(lsb);
#endif
    pBitboard ^= lsb;
    return result;
}

struct Bitboards {
    BitBoard whitePawns { 0 };
    BitBoard whiteKnights { 0 };
    BitBoard whiteBishops { 0 };
    BitBoard whiteRooks { 0 };
    BitBoard whiteQueens { 0 };
    BitBoard whiteKing { 0 };

    BitBoard blackPawns { 0 };

    BitBoard whiteAll { 0 };
    BitBoard blackAll { 0 };
    BitBoard occupied { 0 };
};

extern BitBoard KING_ATTACKS[40];
extern BitBoard KNIGHT_ATTACKS[40];
extern BitBoard WHITE_PAWN_ATTACKS[40];
extern BitBoard BLACK_PAWN_ATTACKS[40];

void initAttackMasks();

Bitboards getBitBoardFromState(const Core::GameState& pState);
Bitboards getBitBoardFromFen(std::string_view pFen);

BitBoard rookAttacksFrom(int pFromSquare, BitBoard pOccupied);
BitBoard bishopAttacksFrom(int pFromSquare, BitBoard pOccupied);

}

#endif // ZERGCHESS_BITBOARDS_H


