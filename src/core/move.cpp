//
// Created by Sven Hockers on 15/09/2025.
//

#include "move.h"
#include "base_types.h"
#include "game_state.h"
#include <stdexcept>
#include <sstream>
#include <cstdlib>

namespace Core {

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
    
    size_t separatorPosition = str.find('-');
    if (separatorPosition == std::string::npos) {
        throw std::invalid_argument("Invalid move format: missing '-'");
    }
    
    // Parse from and to coordinates
    std::string from = str.substr(0, separatorPosition);
    std::string to = str.substr(separatorPosition + 1);
    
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
    if (!mFrom.isValid() || !mTo.isValid()) {
        return false;
    }
    if (mFrom == mTo) {
        return false;
    }

    if (mIsPromotion && mIsEnPassant) {
        return false;
    }

    // check in case of promotiosn that target piece is not null and we move to the highest/lowest row
    if (mIsPromotion) {
        if (mPromotionPiece == PawnType::EMPTY) {
            return false;
        }
        if (!(mTo.mRow == Coordinate::MIN_ROW || mTo.mRow == Coordinate::MAX_ROW)) {
            return false;
        }
    }

    // if en passant move ensure this is valid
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
    return true;
}

bool Move::isPieceMoveValid(Coordinate pFrom, Coordinate pTo, PawnType pPiece, const GameState& pState) const {
    auto [fromRowIndex, fromColIndex] = pFrom.toArrayIndex();
    auto [toRowIndex, toColIndex] = pTo.toArrayIndex();
    int deltaRow = toRowIndex - fromRowIndex;
    int deltaCol = toColIndex - fromColIndex;

    switch (pPiece) {
        case PawnType::WHITE_PAWN:
        case PawnType::BLACK_PAWN: {
            int forward = (pPiece == PawnType::WHITE_PAWN) ? 1 : -1;
            if (deltaCol == 0 && (deltaRow == forward || deltaRow == 2 * forward)) return true;
            if (std::abs(deltaCol) == 1 && deltaRow == forward) return true;
            return false;
        }
        case PawnType::WHITE_KNIGHT: {
            int ar = std::abs(deltaRow), ac = std::abs(deltaCol);
            return (ar == 2 && ac == 1) || (ar == 1 && ac == 2);
        }
        case PawnType::WHITE_BISHOP: {
            if (!(std::abs(deltaRow) == std::abs(deltaCol) && deltaRow != 0)) return false;
            int stepRow = (deltaRow > 0) ? 1 : -1;
            int stepCol = (deltaCol > 0) ? 1 : -1;
            int r = fromRowIndex + stepRow;
            int c = fromColIndex + stepCol;
            while (r != toRowIndex || c != toColIndex) {
                if (pState.getPiece(r, c) != PawnType::EMPTY) { return false; }
                r += stepRow;
                c += stepCol;
            }
            return true;
        }
        case PawnType::WHITE_ROOK: {
            if (!((deltaRow == 0 && deltaCol != 0) || (deltaCol == 0 && deltaRow != 0))) return false;
            int stepRow = (deltaRow == 0) ? 0 : (deltaRow > 0 ? 1 : -1);
            int stepCol = (deltaCol == 0) ? 0 : (deltaCol > 0 ? 1 : -1);
            int r = fromRowIndex + stepRow;
            int c = fromColIndex + stepCol;
            while (r != toRowIndex || c != toColIndex) {
                if (pState.getPiece(r, c) != PawnType::EMPTY) { return false; }
                r += stepRow;
                c += stepCol;
            }
            return true;
        }
        case PawnType::WHITE_QUEEN: {
            int ar = std::abs(deltaRow), ac = std::abs(deltaCol);
            bool isDiag = (ar == ac && ar != 0);
            bool isOrth = (deltaRow == 0 && deltaCol != 0) || (deltaCol == 0 && deltaRow != 0);
            if (!(isDiag || isOrth)) return false;
            int stepRow = (deltaRow == 0) ? 0 : (deltaRow > 0 ? 1 : -1);
            int stepCol = (deltaCol == 0) ? 0 : (deltaCol > 0 ? 1 : -1);
            int r = fromRowIndex + stepRow;
            int c = fromColIndex + stepCol;
            while (r != toRowIndex || c != toColIndex) {
                if (pState.getPiece(r, c) != PawnType::EMPTY) { return false; }
                r += stepRow;
                c += stepCol;
            }
            return true;
        }
        case PawnType::WHITE_KING: { return std::abs(deltaRow) <= 1 && std::abs(deltaCol) <= 1 && (deltaRow != 0 || deltaCol != 0); }
        default: return false;
    }
}

bool Move::isValid(const GameState& pState) const {
    if (!isValid()) { return false; }

    auto [fromRow, fromCol] = mFrom.toArrayIndex();
    auto [toRow, toCol] = mTo.toArrayIndex();
    if (!pState.isValidPosition(fromRow, fromCol) || !pState.isValidPosition(toRow, toCol)) { return false; }

    PawnType movingPiece = pState.getPiece(fromRow, fromCol);
    if (movingPiece == PawnType::EMPTY) { return false; }

    auto isWhitePiece = [](PawnType p){ return std::isupper(toChar(p)) != 0; };
    bool pieceIsWhite = isWhitePiece(movingPiece);
    if (pState.mWhiteToMove != pieceIsWhite) { return false; }

    PawnType destinationPiece = pState.getPiece(toRow, toCol);
    if (destinationPiece != PawnType::EMPTY && (isWhitePiece(destinationPiece) == pieceIsWhite)) { return false; }

    // for passant the destination must be empty and there must be a target aligned
    if (mIsEnPassant) {
        if (destinationPiece != PawnType::EMPTY) { return false; }
        if (!pState.mEnPassantTarget.has_value() || !(mTo == *pState.mEnPassantTarget)) { return false; }
    }

    // check if the piece can move like requested, including path obstruction for sliders
    if (!isPieceMoveValid(mFrom, mTo, movingPiece, pState)) { return false; }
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
