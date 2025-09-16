//
// Created by Sven Hockers on 03/09/2025.
//

#pragma once

#include <string>
#include <cstdint>

namespace ZergChess {
	#ifndef ZERGCHESS_NEGAMAX_AGENT_BASETYPES_H
	#define ZERGCHESS_NEGAMAX_AGENT_BASETYPES_H
	#endif //ZERGCHESS_NEGAMAX_AGENT_BASETYPES_H

	// some basic type alias
	using BitBoard = std::uint64_t;
	using Square = std::int8_t;

	// I use FEN notation to encode the board
	enum class PawnType : char {
			EMPTY = '.',
			// black pieces
			BLACK_PAWN = 'p',
			BLACK_KNIGHT = 'n',
			BLACK_ROOK = 'r',
			BLACK_BISHOP = 'b',
			BLACK_QUEEN = 'q',
			BLACK_KING = 'k',
			// white pieces
			WHITE_PAWN = 'P',
			WHITE_KNIGHT = 'N',
			WHITE_ROOK = 'R',
			WHITE_BISHOP = 'B',
			WHITE_QUEEN = 'Q',
			WHITE_KING = 'K',
		};

	bool isEmpty(PawnType pType);
	char toChar(PawnType pType);
	PawnType fromChar(char pChar);
}
