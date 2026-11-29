//
// Created by Sven Hockers on 27/09/2025.
//

#ifndef ZERGCHESS_ZOBRIST_H
#define ZERGCHESS_ZOBRIST_H

#include <array>
#include <cstdint>
#include "core/headers/gameState.h"

namespace Tables {
	class ZobristHasher {
		public:
			static constexpr int NUM_PIECES = 7;

			static int encodePiece(Core::PawnType pPiece);
			static const ZobristHasher& instance();
			std::uint64_t getHash(const Core::GameState& state) const;
		private:
			ZobristHasher();

			std::array<std::array<std::uint64_t, NUM_PIECES>, Core::GameState::NUM_SQUARES> mPieceSquareKeys{};
			std::uint64_t mSideToMove{};
			// EP file keys: only BOARD_COLS files are valid; index by file (0..BOARD_COLS-1)
			std::array<std::uint64_t, Core::GameState::BOARD_COLS> mEnPassantFileKeys{};
			static constexpr int squareIndex(const int row, const int col) { return row * Core::GameState::BOARD_COLS + col; }
	};
}

#endif //ZERGCHESS_ZOBRIST_H