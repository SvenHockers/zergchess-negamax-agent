//
// Created by Sven Hockers on 27/09/2025.
//
#pragma once

#ifndef ZERGCHESS_TYPES_H
#define ZERGCHESS_TYPES_H
#include <cstdint>
#include "move.h"
#include "bot/tables/transposition_table.h"

struct SearchLimits {
	int maxDepth { 1 };
	std::uint64_t maxNodes { 0 };
	std::uint64_t timeMs { 0 };
};

struct SearchResult {
	Core::Move bestMove {};
	int score { 0 };
	int depth { 0 };
	std::uint64_t nodes { 0 };
};

#endif //ZERGCHESS_TYPES_H