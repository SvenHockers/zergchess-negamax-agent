//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/base_types.h"

namespace ZergChess {
	bool isEmpty(PawnType pType) {
		return pType == PawnType::EMPTY;
	}

	char toChar(PawnType pType) {
		return static_cast<char>(pType);
	}

	PawnType fromChar(char pChar) {
		switch (pChar) {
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