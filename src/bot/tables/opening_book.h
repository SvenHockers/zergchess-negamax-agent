//
// Created by Sven Hockers on 29/09/2025.
//

#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>
#include <string>
#include "core/move.h"

namespace Tables {
    class OpeningBook {
    public:
        void clear();
        void add(std::uint64_t pKey, const std::vector<Core::Move>& pMoves);
        bool find(std::uint64_t pKey, Core::Move& outMove) const;

        bool save(const std::string& pPath) const;
        bool load(const std::string& pPath);

    private:
        std::unordered_map<std::uint64_t, std::vector<Core::Move>> mKeyToMoves;
    };
}


