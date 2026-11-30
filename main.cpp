#include <SFML/Graphics.hpp>
#include "System.h"
#include "Game.h"
 
int main()
{

    Game game;

    game_init(game);

    run(game);

    return EXIT_SUCCESS;
}
