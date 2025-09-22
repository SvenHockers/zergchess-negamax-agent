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
void parseFen(GameState& pState, std::string_view pFen);
std::string createFen(const GameState& pState);
	
std::string getBoardFromState(const GameState& pState);
	
bool isValidFen(std::string_view pFen);

std::string getPieceIcon(PawnType pPiece);
}

