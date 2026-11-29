//
// Created by Sven Hockers on 10/10/2025.
//

#pragma once

#include <cstdint>
#include <unordered_map>
#include <vector>
#include <string>
#include "core/headers/move.h"

namespace Tables {
    class OpeningBook {
    public:
        void clear();
        void add(std::uint64_t pKey, const std::vector<Core::Move>& pMoves);
        bool find(std::uint64_t pKey, Core::Move& outMove) const;

        bool save(const std::string& pPath) const;
        bool load(const std::string& pPath);

        static void generateOpenBook();

    private:
        std::unordered_map<std::uint64_t, std::vector<Core::Move>> mKeyToMoves;
    };
}


