//
// Created by Sven Hockers on 27/09/2025.
//

#include "zobrist.h"
#include <cstdint>
#include <array>

extern const std::uint64_t Random64[781];

using namespace Core;

namespace Tables {
	ZobristHasher::ZobristHasher() {
		std::size_t idx = 0;
		for (int square = 0; square < GameState::NUM_SQUARES; ++square) {
			for (int piece = 0; piece < NUM_PIECES; ++piece) {
				mPieceSquareKeys[square][piece] = Random64[idx % 781];
				++idx;
			}
		}
		mSideToMove = Random64[idx % 781];
		++idx;
		for (int file = 0; file < GameState::BOARD_COLS; ++file) {
			mEnPassantFileKeys[file] = Random64[idx % 781];
			++idx;
		}
	}

	const ZobristHasher& ZobristHasher::instance() {
		static ZobristHasher hasher;
		return hasher;
	}

	int ZobristHasher::encodePiece(PawnType pPiece) {
		switch (pPiece) {
			case PawnType::BLACK_PAWN: return 0;
			case PawnType::WHITE_PAWN: return 1;
			case PawnType::WHITE_KNIGHT: return 2;
			case PawnType::WHITE_BISHOP: return 3;
			case PawnType::WHITE_ROOK: return 4;
			case PawnType::WHITE_KING: return 5;
			case PawnType::WHITE_QUEEN: return 6;
			case PawnType::EMPTY: default: return -1;
		}
	}

	std::uint64_t ZobristHasher::getHash(const GameState& state) const {
		std::uint64_t key = 0ULL;
		for (int row = 0; row < GameState::BOARD_ROWS; ++row) {
			for (int col = 0; col < GameState::BOARD_COLS; ++col) {
				PawnType piece = state.getPiece(row, col);
				int encoding = encodePiece(piece);
				if (encoding >= 0) {
					int square = squareIndex(row, col);
					key ^= mPieceSquareKeys[square][encoding];
				}
			}
		}
		if (state.mWhiteToMove) { key ^= mSideToMove; }
		if (!state.mWhiteToMove && state.mEnPassantTarget.has_value()) {
			// White just double-pushed; EP target is on row 3 (index 2). Black pawns that can capture sit on row 4 (index 3).
			int epCol = colToIndex(state.mEnPassantTarget->mCol);
			int epPawnRow = rowToIndex(state.mEnPassantTarget->mRow) + 1; // row of potential black pawn
			bool eligible = false;
			if (epCol - 1 >= 0 && state.getPiece(epPawnRow, epCol - 1) == PawnType::BLACK_PAWN) eligible = true;
			if (epCol + 1 < GameState::BOARD_COLS && state.getPiece(epPawnRow, epCol + 1) == PawnType::BLACK_PAWN) eligible = true;
			if (eligible) key ^= mEnPassantFileKeys[epCol];
		}
		return key;
	}
}