//
// Created by Sven Hockers on 25/09/2025.
//

#pragma once

#include "core/headers/move.h"
#include "bot/structs.h"
#include "bot/tables/transposition_table.h"
#include "bot/tables/openingBook.h"
#include "bot/search/negamaxWithTT.h"

class Bot {
	public:
		// Run a default search and return the result
		static SearchResult getSearchResult(Core::GameState& pState);

		// Accessors for training/utilities
		static Tables::OpeningBook& openingBook();
		static Tables::TranspositionTable& transpositionTable();
		static void setUseOpeningBook(bool pEnable);

		// Convenience persistence wrappers
		static bool saveOpeningBook(const std::string& pPath) { return openingBook().save(pPath); }
		static bool loadOpeningBook(const std::string& pPath) { return openingBook().load(pPath); }
		static bool saveTranspositionTable(const std::string& pPath) { return transpositionTable().save(pPath); }
		static bool loadTranspositionTable(const std::string& pPath) { return transpositionTable().load(pPath); }

	private:
		static bool sUseOpeningBook;
};