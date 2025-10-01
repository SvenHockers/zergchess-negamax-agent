//
// Created by Sven Hockers on 25/09/2025.
//

#pragma once

#ifndef ZERGCHESS_BITBOARDS_H
#define ZERGCHESS_BITBOARDS_H

#include <cstdint>
#include <string_view>
#include "core/base_types.h"
#include "core/game_state.h"

namespace MoveGen {

using Core::BitBoard;

// Square mapping helpers for 8x5 board
// Returns linear square index in [0, 40) for (row, col)
inline int getSquareIndex(int pRow, int pCol) { return pRow * Core::GameState::BOARD_COLS + pCol; }
// Returns a bitboard with only pSquareIndex bit set
inline BitBoard bbOf(int pSquareIndex) { return BitBoard(1) << pSquareIndex; }
// Returns row [0, 7] for a linear square index
inline int getRow(int pSquareIndex) { return pSquareIndex / Core::GameState::BOARD_COLS; }
// Returns col [0, 4] for a linear square index
inline int getCol(int pSquareIndex) { return pSquareIndex % Core::GameState::BOARD_COLS; }

// Bit operations
// Pops and returns index of least-significant set bit from pBitboard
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

// Attack tables for 8x5 (precomputed once at startup)
extern BitBoard KING_ATTACKS[40];
extern BitBoard KNIGHT_ATTACKS[40];
extern BitBoard WHITE_PAWN_ATTACKS[40];
extern BitBoard BLACK_PAWN_ATTACKS[40];

// Initializes KING_ATTACKS, KNIGHT_ATTACKS and pawn attack masks for 8x5
void initAttackMasks();

// Build bitboards from array-based GameState
Bitboards getBitBoardFromState(const Core::GameState& pState);
Bitboards getBitBoardFromFen(std::string_view pFen);

// Sliding attacks (generated on the fly)
BitBoard rookAttacksFrom(int pFromSquare, BitBoard pOccupied);
BitBoard bishopAttacksFrom(int pFromSquare, BitBoard pOccupied);

}

#endif // ZERGCHESS_BITBOARDS_H


