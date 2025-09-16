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

Move::Move(Coordinate from, Coordinate to, PawnType piece) 
    : mFrom(from), mTo(to), mPiece(piece), mCapturedPiece(PawnType::EMPTY),
      mIsEnPassant(false), mIsPromotion(false), mPromotionPiece(PawnType::EMPTY) {}

Move::Move(Coordinate from, Coordinate to, PawnType piece, PawnType captured_piece)
    : mFrom(from), mTo(to), mPiece(piece), mCapturedPiece(captured_piece),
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

Move Move::fromString(std::string_view move_str) {
    std::string str(move_str);
    
    size_t dash_pos = str.find('-');
    if (dash_pos == std::string::npos) {
        throw std::invalid_argument("Invalid move format: missing '-'");
    }
    
    // Parse from and to coordinates
    std::string from_str = str.substr(0, dash_pos);
    std::string to_str = str.substr(dash_pos + 1);
    
    // Check for promotion
    bool isPromotion = false;
    PawnType promotionPiece = PawnType::EMPTY;
    
    size_t eqPos = to_str.find('=');
    if (eqPos != std::string::npos) {
        isPromotion = true;
        if (eqPos + 1 < to_str.length()) {
            promotionPiece = fromChar(to_str[eqPos + 1]);
        }
        to_str = to_str.substr(0, eqPos);
    }
    
    Coordinate fromCoord = Coordinate::fromString(from_str);
    Coordinate toCoord = Coordinate::fromString(to_str);
    
    Move move(fromCoord, toCoord, PawnType::EMPTY);
    move.mIsPromotion = isPromotion;
    move.mPromotionPiece = promotionPiece;
    
    return move;
}

bool Move::isValid() const {
    return mFrom.isValid() && mTo.isValid() && mPiece != PawnType::EMPTY;
}

Move Move::createEnPassant(Coordinate from, Coordinate to, PawnType piece) {
    Move move(from, to, piece);
    move.mIsEnPassant = true;
    return move;
}

Move Move::createPromotion(Coordinate from, Coordinate to, PawnType piece, PawnType promotion_piece) {
    Move move(from, to, piece);
    move.mIsPromotion = true;
    move.mPromotionPiece = promotion_piece;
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
