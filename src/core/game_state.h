//
// Created by Sven Hockers on 15/09/2025.
//

#pragma once

#include <array>
#include <cstdint>
#include <vector>
#include <cassert>
#include <optional>
#include <string>
#include "base_types.h"
#include "coordinate.h"
#include "move.h"

namespace Core {

#ifndef ZERGCHESS_NEGAMAX_AGENT_GAMESTATE_H
#define ZERGCHESS_NEGAMAX_AGENT_GAMESTATE_H
#endif //ZERGCHESS_NEGAMAX_AGENT_GAMESTATE_H

enum class GameStatus {
    NOT_DONE,
    WHITE_WINS,
    BLACK_WINS,
    DRAW
};

struct GameState {
    static constexpr int BOARD_ROWS = 8;
    static constexpr int BOARD_COLS = 5;
    static constexpr int NUM_SQUARES = BOARD_ROWS * BOARD_COLS;
    std::array<std::array<PawnType, BOARD_COLS>, BOARD_ROWS> mBoard;
    
    BitBoard mBBWhitePawns { 0 };
    BitBoard mBBWhiteKnights { 0 };
    BitBoard mBBWhiteBishops { 0 };
    BitBoard mBBWhiteRooks { 0 };
    BitBoard mBBWhiteQueens { 0 };
    BitBoard mBBWhiteKing { 0 };
    BitBoard mBBBlackPawns { 0 };
    BitBoard mBBWhiteAll { 0 };
    BitBoard mBBBlackAll { 0 };
    BitBoard mBBOccupied { 0 };
    
    bool mWhiteToMove;                          
    std::optional<Coordinate> mEnPassantTarget;  
    int mFullmoveNumber;         
    GameStatus mStatus;
    
    std::vector<Move> mMoveHistory;
    
    GameState();
    GameState(const GameState& pOther) = default;
    GameState& operator=(const GameState& pOther) = default;
    
    std::string toFen() const;
    static GameState fromFen(std::string_view pFen);
    static constexpr const char* INITIAL_FEN = "ppppp/ppppp/ppppp/8/8/8/PPPPPP/KRNB w - 1";
    
    void applyMove(const Move& pMove);
    void undoMove();
    void recomputeBitboards();
    bool isValidPosition(int pRow, int pCol) const;
    PawnType getPiece(int pRow, int pCol) const;
    void setPiece(int pRow, int pCol, PawnType pPiece);
    
    GameStatus checkWinConditions() const;
    bool isDraw() const;
    bool hasLegalMoves() const;
    
    std::string toString() const;
};

}
