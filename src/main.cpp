#include <iostream>
#include "Game.h"
//#include "Fonctions.h"

int main() {
    std::cout << "Hello, World!" << std::endl;
    
    chess::Board board;
    chess::Game game(board);
    game.startGame();

    std::string d2 = "d2";
    std::string d4 = "d4";
    //std::cout << d2 << ":" << static_cast<int>(chess::squareFromString(d4)) << std::endl;


    uint8_t a = static_cast<uint8_t>(d2[1] - '0');
    std::cout << a << std::endl ;
    return 0;
}