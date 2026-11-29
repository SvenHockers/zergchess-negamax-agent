//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/headers/cli.h"
#include "core/headers/parser.h"
#include "core/headers/game.h"
#include <iostream>

int main() {
    Core::initConsole();
    try {
        Core::Game::init(Core::CLI::promptForFen());
    } catch (const std::exception& pE) {
        std::cerr << "Error: " << pE.what() << std::endl;
        return 1;
    }
    return 0;
}