//
// Created by Sven Hockers on 15/09/2025.
//

#include "move.h"
#include "base_types.h"
#include "game_state.h"
#include <stdexcept>
#include <sstream>
#include <cstdlib>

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
    // Coordinates must be valid and different
    if (!mFrom.isValid() || !mTo.isValid()) {
        return false;
    }
    if (mFrom == mTo) {
        return false;
    }

    // Flags must be consistent
    if (mIsPromotion && mIsEnPassant) {
        return false;
    }

    // Promotion must specify a target piece and end on a promotion rank
    if (mIsPromotion) {
        if (mPromotionPiece == PawnType::EMPTY) {
            return false;
        }
        // Only allow promotion when moving to the farthest rank (either side)
        if (!(mTo.mRow == Coordinate::MIN_ROW || mTo.mRow == Coordinate::MAX_ROW)) {
            return false;
        }
    }

    // If en passant is marked, at least ensure a diagonal move by one file
    if (mIsEnPassant) {
        auto [fromRow, fromCol] = mFrom.toArrayIndex();
        auto [toRow, toCol] = mTo.toArrayIndex();
        int dRow = toRow - fromRow;
        int dCol = toCol - fromCol;
        if (std::abs(dCol) != 1) {
            return false;
        }
        if (std::abs(dRow) != 1) {
            return false;
        }
    }

    // Basic structural validity passed
    return true;
}

bool Move::isValid(const GameState& pState) const {
    // First, pass structural checks
    if (!isValid()) {
        return false;
    }

    auto [fromRow, fromCol] = mFrom.toArrayIndex();
    auto [toRow, toCol] = mTo.toArrayIndex();
    if (!pState.isValidPosition(fromRow, fromCol) || !pState.isValidPosition(toRow, toCol)) {
        return false;
    }

    PawnType movingPiece = pState.getPiece(fromRow, fromCol);
    if (movingPiece == PawnType::EMPTY) {
        return false; // no piece to move
    }

    auto isWhitePiece = [](PawnType p){ return std::isupper(toChar(p)) != 0; };
    bool pieceIsWhite = isWhitePiece(movingPiece);
    if (pState.mWhiteToMove != pieceIsWhite) {
        return false; // wrong side to move
    }

    PawnType destPiece = pState.getPiece(toRow, toCol);
    if (destPiece != PawnType::EMPTY && (isWhitePiece(destPiece) == pieceIsWhite)) {
        return false; // destination occupied by own piece
    }

    // En passant sanity: destination square must be empty, and there must be a target square aligned
    if (mIsEnPassant) {
        if (destPiece != PawnType::EMPTY) {
            return false;
        }
        if (!pState.mEnPassantTarget.has_value() || !(mTo == *pState.mEnPassantTarget)) {
            return false;
        }
    }

    return true;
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
