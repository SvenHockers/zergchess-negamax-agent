//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/base_types.h"

namespace ZergChess {
	bool isEmpty(PawnType pt) {
		return pt == PawnType::EMPTY;
	}

	char toChar(PawnType pt) {
		return static_cast<char>(pt);
	}

	PawnType fromChar(char c) {
		switch (c) {
			case '.': return PawnType::EMPTY;
			case 'p': return PawnType::BLACK_PAWN;
			case 'P': return PawnType::WHITE_PAWN;
			case 'N': return PawnType::WHITE_KNIGHT;
			case 'B': return PawnType::WHITE_BISHOP;
			case 'R': return PawnType::WHITE_ROOK;
			case 'Q': return PawnType::WHITE_QUEEN;
			case 'K': return PawnType::WHITE_KING;
			default:  return PawnType::EMPTY;
		}
	}
}