//
// Created by Sven Hockers on 27/09/2025.
//

#include "game.h"
#include "bot/bot.h"
#include "cli.h"
#include "bot/search/negamax_with_tt.h"
// training helpers
#include "bot/tables/hashing/zobrist.h"
#include "bot/tables/opening_book.h"
#include "bot/tables/transposition_table.h"
#include <unordered_map>
#include <string>

namespace Core {
	PlayerSide Game::sPlayerSide = PlayerSide::HUMAN_WHITE_BOT_BLACK;

	void Game::init(const std::string& pFen) {
		Move lastBotMove;

		std::string gameFen = pFen.empty() ? CLI::promptForFen() : pFen;
		GameState state = GameState::fromFen(gameFen);
		sPlayerSide = CLI::promptForSide();

		CLI::showHeader();
		while (state.mStatus == GameStatus::NOT_DONE) {
			CLI::clearScreen();
			CLI::showHeader();
			CLI::showBoard(state);
			CLI::showGameStatus(state);
			if (lastBotMove.isValid()) { CLI::showMoveResult("Bot Moved", true, lastBotMove.toString() + "\n"); }

			CLI::showPrompt(state);

			if (isPlayerMove(sPlayerSide, state)) {
				std::string input = CLI::getUserInput();
				Command cmd = CLI::routeCmd(input);
				if (cmd == Command::QUIT) { break; }
				executeCmd(cmd, input, state);
			} else {
				Move botMove = Game::getBotMove(state);
				if (botMove.isValid(state)) {
					state.applyMove(botMove);
					lastBotMove = botMove;
				} else {
					// TODO: how should I handle this case? Just reprompt?
					CLI::showMoveResult("BOT", false, "Bot failed to make a valid move");
					break;
				}
			}
		}
		if (state.mStatus != GameStatus::NOT_DONE) { CLI::showGameOver(state); }
	}

	void Game::trainBot() {
		// Minimal self-play to populate opening book with top-1 move per position
		Tables::OpeningBook& book = Bot::openingBook();
		Tables::TranspositionTable& tt = Bot::transpositionTable();
		Bot::setUseOpeningBook(false); // avoid bootstrapping from an existing book
		book.clear();

		const int kGames = 50;
		const int kMaxPly = 16;

		std::unordered_map<std::uint64_t, std::unordered_map<std::string, int>> counts;

		for (int g = 0; g < kGames; ++g) {
			GameState s = GameState::fromFen(GameState::INITIAL_FEN);
			for (int ply = 0; ply < kMaxPly; ++ply) {
				if (s.mStatus != GameStatus::NOT_DONE) { break; }
				// Keep TT small/clean across plies
                tt.clear();
				SearchResult res = Bot::getSearchResult(s);
				if (!res.bestMove.isValid(s)) { break; }
                std::uint64_t key = Tables::ZobristHasher::instance().getHash(s);
				std::string moveStr = res.bestMove.toString();
				counts[key][moveStr]++;
				s.applyMove(res.bestMove);
			}
		}

		// Finalize: keep top-1 move per key
		for (auto& [key, mvCounts] : counts) {
			std::string bestMoveStr;
			int bestCount = -1;
			for (auto& [m, c] : mvCounts) {
				if (c > bestCount) { bestCount = c; bestMoveStr = m; }
			}
			if (!bestMoveStr.empty()) {
				Core::Move mv = Core::Move::fromString(bestMoveStr);
				book.add(key, { mv });
			}
		}

		Bot::setUseOpeningBook(true);
	}

	bool Game::isPlayerMove(PlayerSide pSide, const GameState& pState) {
		switch (pSide) {
			case PlayerSide::HUMAN_WHITE_BOT_BLACK: return pState.mWhiteToMove;
			case PlayerSide::HUMAN_BLACK_BOT_WHITE: return !pState.mWhiteToMove;
			case PlayerSide::BOTH_HUMAN: return true;
			default: return false;
		}
	}

	void Game::executeCmd(Command pCmd, const std::string &pInput, GameState &pState) {
		switch (pCmd) {
			case Command::HELP:
				CLI::showHelp();
				break;
			case Command::UNDO:
				if (!pState.mMoveHistory.empty()) {
					pState.undoMove();
					CLI::showMoveResult("undo", true, "Move undone");
				} else { CLI::showMoveResult("undo", false, "No moves in moveHistory"); } break;
			case Command::FEN:
				CLI::showFen(pState);
				break;
			case Command::LOAD: {
				std::string newFen = CLI::promptForFen();
				pState = GameState::fromFen(newFen);
				CLI::showMoveResult("load", true, "New FEN loaded");
				sPlayerSide = CLI::promptForSide();
			} break;
			case Command::MOVE:
				try {
					std::string rawInput = pInput;
					Move move = Move::fromString(rawInput);
					if (!move.isValid(pState)) {
						CLI::showMoveResult(rawInput, false, "Invalid move");
						break;
					}
					pState.applyMove(move);
					CLI::showMoveResult(rawInput, true, "Move applied");
				} catch (const std::exception& e) {
					CLI::showMoveResult(e.what(), false, "Invalid move");
				} break;
			default:
				CLI::showMoveResult(pInput, false, "Unknown command");
				break;
		}
	}

	// TODO: once I've figured out how to properly handle the bot we can rewrite this part to streamline it!
	Move Game::getBotMove(GameState &pState) {
		return Bot::getSearchResult(pState).bestMove; // assume only exploitation during play
	}

}