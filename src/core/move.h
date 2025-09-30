//
// Created by Sven Hockers on 15/09/2025.
//

#pragma once

#include <string>
#include <string_view>
#include "base_types.h"
#include "coordinate.h"

namespace Core {
struct GameState;

#ifndef ZERGCHESS_NEGAMAX_AGENT_MOVE_H
#define ZERGCHESS_NEGAMAX_AGENT_MOVE_H
#endif //ZERGCHESS_NEGAMAX_AGENT_MOVE_H

struct Move {
    Coordinate mFrom;
    Coordinate mTo;
    PawnType mPiece;
    PawnType mCapturedPiece;
    bool mIsEnPassant;
    bool mIsPromotion;
    PawnType mPromotionPiece;
    
    Move();
    Move(Coordinate pFrom, Coordinate pTo, PawnType pPiece);
    Move(Coordinate pFrom, Coordinate pTo, PawnType pPiece, PawnType pCapturedPiece);
    Move(const std::string& pMoveStr);
    
    std::string toString() const;
    static Move fromString(std::string_view pMoveStr);
    
    bool isValid() const;
    bool isValid(const GameState& pState) const;
    bool isPieceMoveValid(Coordinate pFrom, Coordinate pTo, PawnType pPiece, const GameState& pState) const;
    static Move createEnPassant(Coordinate pFrom, Coordinate pTo, PawnType pPiece);
    static Move createPromotion(Coordinate pFrom, Coordinate pTo, PawnType pPiece, PawnType pPromotionPiece);
    
    bool operator==(const Move& pOther) const;
    bool operator!=(const Move& pOther) const;
};

}
