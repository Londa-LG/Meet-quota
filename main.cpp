#include <SFML/Graphics.hpp>
#include "System.h"
#include "Game.h"
 
int main()
{
    /*sf::RenderWindow window(sf::VideoMode(800,600), "Meet your quota");
    window.setFramerateLimit(60);

    AssetManager am = asset_manager_generation();
    Entity player = player_generation(am);
    Entity npc = npc_generation(am,84,{10,200},{300,200});

    // Items
    Entity axe = axe_generate_default(am,{50,50});
    Entity wood = wood_generate_default(am,{80,50});
    Entity coin = coin_generate_default(am,{110,50});
    Entity knife = knife_generate_default(am,{140,50});
    Entity shovel = shovel_generate_default(am,{170,50});
    Entity pickaxe = pickaxe_generate_default(am,{200,50});

    // Game loop
    while (window.isOpen())
    {
        sf::Event event;
        while(window.pollEvent(event))
        {
            if(event.type == sf::Event::Closed)
            {
                window.close();
            }

          input_handler(event,player);
        }

        player_movement(player);
        npc_movement(npc);
        npc_walk_to_destination(npc);

        window.clear(sf::Color::White);
        window.draw(axe.sprite);
        window.draw(wood.sprite);
        window.draw(coin.sprite);
        window.draw(knife.sprite);
        window.draw(shovel.sprite);
        window.draw(pickaxe.sprite);
        npc_draw(npc,window);
        player_draw(player,window);
        window.display();
    }
    */

    Game game;

    game_init(game);

    run(game);

    return EXIT_SUCCESS;
}
