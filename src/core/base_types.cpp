//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/base_types.h"

namespace ZergChess {
	bool is_empty(PawnType pt) {
		return pt == PawnType::Empty;
	}

	char to_char(PawnType pt) {
		return static_cast<char>(pt);
	}

	PawnType from_char(char c) {
		switch (c) {
			case '.': return PawnType::Empty;
			case 'P': return PawnType::WhitePawn;
			case 'N': return PawnType::WhiteKnight;
			case 'B': return PawnType::WhiteBishop;
			case 'R': return PawnType::WhiteRook;
			case 'Q': return PawnType::WhiteQueen;
			case 'K': return PawnType::WhiteKing;

			case 'p': return PawnType::BlackPawn;
			case 'n': return PawnType::BlackKnight;
			case 'b': return PawnType::BlackBishop;
			case 'r': return PawnType::BlackRook;
			case 'q': return PawnType::BlackQueen;
			case 'k': return PawnType::BlackKing;

			default:  return PawnType::Empty;
		}
	}
}