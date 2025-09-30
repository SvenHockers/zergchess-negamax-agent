//
// Created by Sven Hockers on 23/09/2025.
//

#include "bot/movegen/movegen.h"
#include "bot/movegen/bitboards.h"
#include "core/bitboard.h"
#include "core/attack_bb.h"
#include <cctype>

using namespace Core;

namespace MoveGen {
    void generateAllPseudoLegalMoves(const GameState& pState, std::vector<Move>& pOut) {
        static bool sInited = false;
        if (!sInited) { Core::AttackBB::init(); sInited = true; }
        pOut.clear();
        pOut.reserve(64);

        // Build bitboards from current array board (non-invasive integration)
        // Use persistent bitboards from GameState
        Bitboards bb;
        bb.whitePawns = pState.mBBWhitePawns;
        bb.whiteKnights = pState.mBBWhiteKnights;
        bb.whiteBishops = pState.mBBWhiteBishops;
        bb.whiteRooks = pState.mBBWhiteRooks;
        bb.whiteQueens = pState.mBBWhiteQueens;
        bb.whiteKing = pState.mBBWhiteKing;
        bb.blackPawns = pState.mBBBlackPawns;
        bb.whiteAll = pState.mBBWhiteAll;
        bb.blackAll = pState.mBBBlackAll;
        bb.occupied = pState.mBBOccupied;

        auto squareToCoord = [&](int pSq) {
            int r = getRow(pSq);
            int c = getCol(pSq);
            return Coordinate::fromArrayIndex(r, c);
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

        BitBoard own = pState.mWhiteToMove ? bb.whiteAll : bb.blackAll;
        BitBoard opp = pState.mWhiteToMove ? bb.blackAll : bb.whiteAll;
        BitBoard empty = ~bb.occupied;

        // Generate Pawn moves
        if (pState.mWhiteToMove) {
            BitBoard pawns = bb.whitePawns;
            BitBoard tmp = pawns;
            while (tmp) {
                int from = popLsbIndex(tmp);
                int fromR = getRow(from), fromC = getCol(from);
                // single push
                int toR = fromR + 1; int toC = fromC;
                if (toR < GameState::BOARD_ROWS) {
                    int to = getSquareIndex(toR, toC);
                    if ((bbOf(to) & bb.occupied) == 0) {
                        bool promo = (toR == GameState::BOARD_ROWS - 1);
                        emitMove(from, to, PawnType::WHITE_PAWN, false, promo, promo ? PawnType::WHITE_QUEEN : PawnType::EMPTY);
                    }
                }
                // captures
                BitBoard caps = Core::AttackBB::WHITE_PAWN_ATTACKS[from] & opp;
                BitBoard ct = caps;
                while (ct) { int to = popLsbIndex(ct); emitMove(from, to, PawnType::WHITE_PAWN); }
                // en passant (if present)
                if (pState.mEnPassantTarget.has_value()) {
                    int epSq = getSquareIndex(pState.mEnPassantTarget->mRow, pState.mEnPassantTarget->mCol);
                    if (Core::AttackBB::WHITE_PAWN_ATTACKS[from] & bbOf(epSq)) { emitMove(from, epSq, PawnType::WHITE_PAWN, true, false); }
                }
            }
        } else {
            BitBoard pawns = bb.blackPawns;
            BitBoard tmp = pawns;
            while (tmp) {
                int from = popLsbIndex(tmp);
                int fromR = getRow(from), fromC = getCol(from);
                // single push (black moves down)
                int toR = fromR - 1; int toC = fromC;
                if (toR >= 0) {
                    int to = getSquareIndex(toR, toC);
                    if ((bbOf(to) & bb.occupied) == 0) {
                        emitMove(from, to, PawnType::BLACK_PAWN);
                    }
                }
                BitBoard caps = Core::AttackBB::BLACK_PAWN_ATTACKS[from] & opp;
                BitBoard ct = caps;
                while (ct) { int to = popLsbIndex(ct); emitMove(from, to, PawnType::BLACK_PAWN); }
                if (pState.mEnPassantTarget.has_value()) {
                    int epSq = getSquareIndex(pState.mEnPassantTarget->mRow, pState.mEnPassantTarget->mCol);
                    if (Core::AttackBB::BLACK_PAWN_ATTACKS[from] & bbOf(epSq)) { emitMove(from, epSq, PawnType::BLACK_PAWN, true, false); }
                }
            }
        }

        // Generate Knight moves
        if (pState.mWhiteToMove) {
            BitBoard k = bb.whiteKnights; while (k) { int from = popLsbIndex(k); BitBoard moves = Core::AttackBB::KNIGHT_ATTACKS[from] & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::WHITE_KNIGHT); } }
        } else {
            BitBoard k = 0; // no black knights currently
            while (k) { int from = popLsbIndex(k); BitBoard moves = Core::AttackBB::KNIGHT_ATTACKS[from] & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::BLACK_PAWN); } }
        }

        // Generate Bishop moves
        if (pState.mWhiteToMove) {
            BitBoard b = bb.whiteBishops; while (b) { int from = popLsbIndex(b); BitBoard moves = bishopAttacksFrom(from, bb.occupied) & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::WHITE_BISHOP); } }
        }

        // Generate Rook moves
        if (pState.mWhiteToMove) {
            BitBoard r = bb.whiteRooks; while (r) { int from = popLsbIndex(r); BitBoard moves = rookAttacksFrom(from, bb.occupied) & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::WHITE_ROOK); } }
        }

        // Generate Queen moves
        if (pState.mWhiteToMove) {
            BitBoard q = bb.whiteQueens; while (q) { int from = popLsbIndex(q); BitBoard moves = (rookAttacksFrom(from, bb.occupied) | bishopAttacksFrom(from, bb.occupied)) & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::WHITE_QUEEN); } }
        }

        // Generate King moves
        if (pState.mWhiteToMove) {
            BitBoard k = bb.whiteKing; while (k) { int from = popLsbIndex(k); BitBoard moves = Core::AttackBB::KING_ATTACKS[from] & ~own; BitBoard t = moves; while (t) { int to = popLsbIndex(t); emitMove(from, to, PawnType::WHITE_KING); } }
        }
    }
}


