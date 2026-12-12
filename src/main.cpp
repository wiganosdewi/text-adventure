#include "game.hpp"


int main() {
    Game game;

    while (true) {
        game.update();

        game.output_state();
    }
}
