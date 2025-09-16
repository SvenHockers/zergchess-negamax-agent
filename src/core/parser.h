//
// Created by Sven Hockers on 14/09/2025.
//
#pragma once

#include <string>
#include <array>
#include <map>
#include "base_types.h"

namespace ZergChess {
	#ifndef ZERGCHESS_NEGAMAX_AGENT_PARSER_H
	#define ZERGCHESS_NEGAMAX_AGENT_PARSER_H

	#endif //ZERGCHESS_NEGAMAX_AGENT_PARSER_H

	struct GameState;

void initConsole();
void parseFen(GameState& state, std::string_view fen);
std::string createFen(const GameState& state);
	
std::string board(const GameState& state);
	
bool isValidFen(std::string_view fen);

std::string getPieceIcon(PawnType piece);
}

