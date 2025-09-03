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
			Empty = '.',
			// black pieces
			BlackPawn = 'p',
			BlackKnight = 'n',
			BlackRook = 'r',
			BlackBishop = 'b',
			BlackQueen = 'q',
			BlackKing = 'k',
			// white pieces
			WhitePawn = 'P',
			WhiteKnight = 'N',
			WhiteRook = 'R',
			WhiteBishop = 'B',
			WhiteQueen = 'Q',
			WhiteKing = 'K',
		};

	bool is_empty(PawnType pt);
	char to_char(PawnType pt);
	PawnType from_char(char c);
}
