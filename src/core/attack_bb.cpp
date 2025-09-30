//
// Created by Sven Hockers on 25/09/2025.
//

#include "core/attack_bb.h"
#include "core/bitboard.h"
#include "core/game_state.h"

namespace Core::AttackBB {

BitBoard KING_ATTACKS[40] = {};
BitBoard KNIGHT_ATTACKS[40] = {};
BitBoard WHITE_PAWN_ATTACKS[40] = {};
BitBoard BLACK_PAWN_ATTACKS[40] = {};

static inline bool inBounds(int pRow, int pCol) {
    return pRow >= 0 && pRow < GameState::BOARD_ROWS && pCol >= 0 && pCol < GameState::BOARD_COLS;
}

void init() {
    using namespace Core::BB;
    for (int r = 0; r < GameState::BOARD_ROWS; ++r) {
        for (int c = 0; c < GameState::BOARD_COLS; ++c) {
            int sq = squareIndex(r, c);

            BitBoard kingAttacks = 0;
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) { continue; }
                    int nr = r + dr;
                    int nc = c + dc;
                    if (inBounds(nr, nc)) { kingAttacks |= bbOf(squareIndex(nr, nc)); }
                }
            }
            KING_ATTACKS[sq] = kingAttacks;

            BitBoard knightAttacks = 0;
            const int kdr[8] = { 2, 2, 1, 1, -1, -1, -2, -2 };
            const int kdc[8] = { 1, -1, 2, -2, 2, -2, 1, -1 };
            for (int i = 0; i < 8; ++i) {
                int nr = r + kdr[i];
                int nc = c + kdc[i];
                if (inBounds(nr, nc)) { knightAttacks |= bbOf(squareIndex(nr, nc)); }
            }
            KNIGHT_ATTACKS[sq] = knightAttacks;

            BitBoard wpa = 0, bpa = 0;
            int wr1 = r + 1, wcL = c - 1, wcR = c + 1;
            if (inBounds(wr1, wcL)) { wpa |= bbOf(squareIndex(wr1, wcL)); }
            if (inBounds(wr1, wcR)) { wpa |= bbOf(squareIndex(wr1, wcR)); }

            int br1 = r - 1, bcL = c - 1, bcR = c + 1;
            if (inBounds(br1, bcL)) { bpa |= bbOf(squareIndex(br1, bcL)); }
            if (inBounds(br1, bcR)) { bpa |= bbOf(squareIndex(br1, bcR)); }

            WHITE_PAWN_ATTACKS[sq] = wpa;
            BLACK_PAWN_ATTACKS[sq] = bpa;
        }
    }
}

}


