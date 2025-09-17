//
// Created by Sven Hockers on 03/09/2025.
//

#include "core/cli_interface.h"
#include "core/parser.h"
#include <iostream>

int main() {
    ZergChess::initConsole();
    try {
        std::string initFen = ZergChess::CLI::promptForFen();
        ZergChess::CLI::runGame(initFen);
    } catch (const std::exception& pE) {
        std::cerr << "Error: " << pE.what() << std::endl;
        return 1;
    }
    return 0;
}