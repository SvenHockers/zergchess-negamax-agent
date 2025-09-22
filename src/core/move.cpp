//
// Created by Sven Hockers on 15/09/2025.
//

#include "move.h"
#include "base_types.h"
#include <stdexcept>
#include <sstream>

namespace ZergChess {

Move::Move() : mFrom(), mTo(), mPiece(PawnType::EMPTY), mCapturedPiece(PawnType::EMPTY),
               mIsEnPassant(false), mIsPromotion(false), mPromotionPiece(PawnType::EMPTY) {}

Move::Move(Coordinate pFrom, Coordinate pTo, PawnType pPiece)
    : mFrom(pFrom), mTo(pTo), mPiece(pPiece), mCapturedPiece(PawnType::EMPTY),
      mIsEnPassant(false), mIsPromotion(false), mPromotionPiece(PawnType::EMPTY) {}

Move::Move(Coordinate pFrom, Coordinate pTo, PawnType pPiece, PawnType pCapturedPiece)
    : mFrom(pFrom), mTo(pTo), mPiece(pPiece), mCapturedPiece(pCapturedPiece),
      mIsEnPassant(false), mIsPromotion(false), mPromotionPiece(PawnType::EMPTY) {}

Move::Move(const std::string& pMoveStr) {
    *this = fromString(pMoveStr);
}

std::string Move::toString() const {
    std::ostringstream oss;
    oss << mFrom.toString() << "-" << mTo.toString();
    
    if (mIsPromotion) {
        oss << "=" << toChar(mPromotionPiece);
    }
    
    return oss.str();
}

Move Move::fromString(std::string_view pMove) {
    std::string str(pMove);
    
    size_t seperatorPosition = str.find('-');
    if (seperatorPosition == std::string::npos) {
        throw std::invalid_argument("Invalid move format: missing '-'");
    }
    
    // Parse from and to coordinates
    std::string from = str.substr(0, seperatorPosition);
    std::string to = str.substr(seperatorPosition + 1);
    
    // Check for promotion
    bool isPromotion = false;
    PawnType promotionPiece = PawnType::EMPTY;
    
    size_t eqPos = to.find('=');
    if (eqPos != std::string::npos) {
        isPromotion = true;
        if (eqPos + 1 < to.length()) {
            promotionPiece = fromChar(to[eqPos + 1]);
        }
        to = to.substr(0, eqPos);
    }
    
    Coordinate fromCoordinate = Coordinate::fromString(from);
    Coordinate toCoordinate = Coordinate::fromString(to);
    
    Move move(fromCoordinate, toCoordinate, PawnType::EMPTY);
    move.mIsPromotion = isPromotion;
    move.mPromotionPiece = promotionPiece;
    
    return move;
}

bool Move::isValid() const {
    return mFrom.isValid() && mTo.isValid() && mPiece != PawnType::EMPTY;
}

Move Move::createEnPassant(Coordinate pFrom, Coordinate pTo, PawnType pPiece) {
    Move move(pFrom, pTo, pPiece);
    move.mIsEnPassant = true;
    return move;
}

Move Move::createPromotion(Coordinate pFrom, Coordinate pTo, PawnType pPiece, PawnType pPromotionPiece) {
    Move move(pFrom, pTo, pPiece);
    move.mIsPromotion = true;
    move.mPromotionPiece = pPromotionPiece;
    return move;
}

bool Move::operator==(const Move& pOther) const {
    return mFrom == pOther.mFrom && mTo == pOther.mTo && 
           mPiece == pOther.mPiece && mCapturedPiece == pOther.mCapturedPiece &&
           mIsEnPassant == pOther.mIsEnPassant && mIsPromotion == pOther.mIsPromotion &&
           mPromotionPiece == pOther.mPromotionPiece;
}

bool Move::operator!=(const Move& pOther) const {
    return !(*this == pOther);
}

}
