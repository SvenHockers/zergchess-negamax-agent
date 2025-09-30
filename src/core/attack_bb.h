//
// Created by Sven Hockers on 25/09/2025.
//

#pragma once

#ifndef ZERGCHESS_CORE_ATTACKS_8X5_H
#define ZERGCHESS_CORE_ATTACKS_8X5_H

#include <cstdint>
#include "base_types.h"

namespace Core::AttackBB {

extern BitBoard KING_ATTACKS[40];
extern BitBoard KNIGHT_ATTACKS[40];
extern BitBoard WHITE_PAWN_ATTACKS[40];
extern BitBoard BLACK_PAWN_ATTACKS[40];

void init();

}

#endif // ZERGCHESS_CORE_ATTACKS_8X5_H


