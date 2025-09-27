//
// Created by Sven Hockers on 27/09/2025.
//

#pragma once

#include <string>

#include "cli.h"
#include "game_state.h"
#include "player_side.h"

#ifndef ZERGCHESS_GAME_H
#define ZERGCHESS_GAME_H

namespace Core {
	class Game {
		public:
			static void init(const std::string& pFen = "");
			static void processCommand(const std::string& pCommand, GameState& pState);

		private:
			static PlayerSide sPlayerSide;

			static bool isPlayerMove(PlayerSide pSide, const GameState& pState);
			static void executeCmd(Command pCmd, const std::string& pInput, GameState& pState);
			static Core::Move getBotMove(GameState& pState);
			static Core::Move trainBot(GameState& pState);
	};
}

#endif //ZERGCHESS_GAME_H