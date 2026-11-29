//
// Created by Sven Hockers on 01/10/2025.
//

#include "bot/movegen/movegen.h"
#include "bot/movegen/bitboards.h"
#include "core/headers/bitboard.h"
#include "core/headers/attackBB.h"
#include <cctype>

using namespace Core;

namespace MoveGen {
    void generateMoves(const GameState& pState, std::vector<Move>& pOut) {
        static bool sInited = false;
        if (!sInited) { AttackBB::init(); sInited = true; }
        pOut.clear();
        pOut.reserve(64);

        Bitboards bb;
        bb.whitePawns = pState.mBBWhitePawns;
        bb.whiteKnights = pState.mBBWhiteKnights;
        bb.whiteBishops = pState.mBBWhiteBishops;
        bb.whiteRooks = pState.mBBWhiteRooks;
        bb.whiteKing = pState.mBBWhiteKing;
        bb.blackPawns = pState.mBBBlackPawns;
        bb.whiteAll = pState.mBBWhiteAll;
        bb.blackAll = pState.mBBBlackAll;
        bb.occupied = pState.mBBOccupied;

        auto squareToCoord = [&](int pSquare) {
            int row = getRow(pSquare);
            int col = getCol(pSquare);
            return Coordinate::fromArrayIndex(row, col);
        };

        auto emitMove = [&](int pFromSq, int pToSq, PawnType pPiece, bool pIsEP=false, bool pIsPromo=false, PawnType pPromoPiece=PawnType::EMPTY){
            Coordinate from = squareToCoord(pFromSq);
            Coordinate to = squareToCoord(pToSq);
            Move m(from, to, pPiece);
            if (pIsEP) m.mIsEnPassant = true;
            if (pIsPromo) { m.mIsPromotion = true; m.mPromotionPiece = pPromoPiece; }
            // Keep existing validation in place for now to preserve correctness
            if (m.isValid(pState)) pOut.push_back(m);
        };

        BitBoard ownBB = pState.mWhiteToMove ? bb.whiteAll : bb.blackAll;
        BitBoard opponentBB = pState.mWhiteToMove ? bb.blackAll : bb.whiteAll;

        if (pState.mWhiteToMove) {
            BitBoard pawns = bb.whitePawns;
            BitBoard tempBB = pawns;
            while (tempBB) {
                int from = popLsbIndex(tempBB);
                int fromRow = getRow(from);
                int fromCol = getCol(from);
                int toRow = fromRow + 1; int toCol = fromCol;
                if (toRow < GameState::BOARD_ROWS) {
                    int to = getSquareIndex(toRow, toCol);
                    if ((bbOf(to) & bb.occupied) == 0) {
                        bool isPromotion = (toRow == GameState::BOARD_ROWS - 1);
                        emitMove(from, to, PawnType::WHITE_PAWN, false, isPromotion, isPromotion ? PawnType::WHITE_ROOK : PawnType::EMPTY);
                    }
                }
                // captures
                BitBoard captures = AttackBB::WHITE_PAWN_ATTACKS[from] & opponentBB;
                BitBoard ct = captures;
                while (ct) { int to = popLsbIndex(ct); emitMove(from, to, PawnType::WHITE_PAWN); }
                if (pState.mEnPassantTarget.has_value()) {
                    int epSq = getSquareIndex(pState.mEnPassantTarget->mRow, pState.mEnPassantTarget->mCol);
                    if (AttackBB::WHITE_PAWN_ATTACKS[from] & bbOf(epSq)) { emitMove(from, epSq, PawnType::WHITE_PAWN, true, false); }
                }
            }
        } else {
            BitBoard pawns = bb.blackPawns;
            BitBoard tmp = pawns;
            while (tmp) {
                int from = popLsbIndex(tmp);
                int fromRow = getRow(from);
                int fromCol = getCol(from);
                int toRow = fromRow - 1;
                int toCol = fromCol;
                if (toRow >= 0) {
                    int to = getSquareIndex(toRow, toCol);
                    if ((bbOf(to) & bb.occupied) == 0) { emitMove(from, to, PawnType::BLACK_PAWN); }
                }
                BitBoard captures = AttackBB::BLACK_PAWN_ATTACKS[from] & opponentBB;
                BitBoard ct = captures;
                while (ct) { int to = popLsbIndex(ct); emitMove(from, to, PawnType::BLACK_PAWN); }
                if (pState.mEnPassantTarget.has_value()) {
                    int epSq = getSquareIndex(pState.mEnPassantTarget->mRow, pState.mEnPassantTarget->mCol);
                    if (AttackBB::BLACK_PAWN_ATTACKS[from] & bbOf(epSq)) { emitMove(from, epSq, PawnType::BLACK_PAWN, true, false); }
                }
            }
        }

        if (pState.mWhiteToMove) {
            BitBoard knightBB = bb.whiteKnights;
            BitBoard bishopBB = bb.whiteBishops;
            BitBoard rookBB = bb.whiteRooks;
            BitBoard kingBB = bb.whiteKing;
            while (knightBB) {
                int from = popLsbIndex(knightBB);
                BitBoard moves = AttackBB::KNIGHT_ATTACKS[from] & ~ownBB;
                BitBoard t = moves;
                while (t) {
                    int to = popLsbIndex(t);
                    emitMove(from, to, PawnType::WHITE_KNIGHT);
                }
            }
            while (bishopBB) {
                int from = popLsbIndex(bishopBB);
                BitBoard moves = bishopAttacksFrom(from, bb.occupied) & ~ownBB;
                BitBoard t = moves;
                while (t) {
                    int to = popLsbIndex(t);
                    emitMove(from, to, PawnType::WHITE_BISHOP);
                }
            }
            while (rookBB) {
                int from = popLsbIndex(rookBB);
                BitBoard moves = rookAttacksFrom(from, bb.occupied) & ~ownBB;
                BitBoard t = moves;
                while (t) {
                    int to = popLsbIndex(t);
                    emitMove(from, to, PawnType::WHITE_ROOK);
                }
            }
            while (kingBB) {
                int from = popLsbIndex(kingBB);
                BitBoard moves = AttackBB::KING_ATTACKS[from] & ~ownBB;
                BitBoard t = moves;
                while (t) {
                    int to = popLsbIndex(t);
                    emitMove(from, to, PawnType::WHITE_KING);
                }
            }
        }
    }
}


