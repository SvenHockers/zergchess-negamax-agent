//
// Created by Sven Hockers on 03/09/2025.
//
#pragma once

#include <string>
#include <array>

namespace ZergChess {
	#ifndef ZERGCHESS_NEGAMAX_AGENT_PARSER_H
	#define ZERGCHESS_NEGAMAX_AGENT_PARSER_H

	#endif //ZERGCHESS_NEGAMAX_AGENT_PARSER_H

	struct GameState;

	void parse_fen(GameState& S, std::string_view fen);
	std::string board_ascii(const GameState& S);
}

