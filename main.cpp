#include "Game.hpp"
#include "Windows.h"


int main() {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Game game;
    game.run();
    return 0;
}