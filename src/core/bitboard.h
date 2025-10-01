//
// Created by Sven Hockers on 25/09/2025.
//

#pragma once

#ifndef ZERGCHESS_CORE_BITBOARD_H
#define ZERGCHESS_CORE_BITBOARD_H

#include <cstdint>
#include "base_types.h"
#include "game_state.h"

namespace Core::BB {

// Mapping helpers
inline int squareIndex(int pRow, int pCol) { return pRow * GameState::BOARD_COLS + pCol; }
inline BitBoard bbOf(int pSquareIndex) { return BitBoard(1) << pSquareIndex; }
inline int rowOf(int pSquareIndex) { return pSquareIndex / GameState::BOARD_COLS; }
inline int colOf(int pSquareIndex) { return pSquareIndex % GameState::BOARD_COLS; }

// Bit operations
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

}

#endif // ZERGCHESS_CORE_BITBOARD_H


