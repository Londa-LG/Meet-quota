#include <SFML/Graphics.hpp>
#include "Entity.h"
 
int main()
{
    sf::RenderWindow window(sf::VideoMode(800,600), "Meet your quota");
    window.setFramerateLimit(60);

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
        }

        window.clear(sf::Color::White);
        window.display();
    }

    return EXIT_SUCCESS;
}
