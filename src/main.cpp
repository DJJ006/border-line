#include "Game.hpp"
#include <iostream>

int main(){
    Game game("data/rules.txt", "data/travelers.txt", "data/save.txt");

    if(!game.initialize()){
        std::cerr << "Error: failed to initialize BorderLine.\n";
        return 1;
    }

    game.run();
    return 0;
}