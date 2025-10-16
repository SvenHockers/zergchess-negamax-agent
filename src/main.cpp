//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/cli.h"
#include "core/parser.h"
#include "game.h"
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