#include "System.h"

void input_handler(sf::Event &event,Entity &player)
{
  if(event.type == sf::Event::KeyPressed)
  {
    if(event.key.code == sf::Keyboard::A)
    {
      player.movement.moving_left = true;
    }
    if(event.key.code == sf::Keyboard::D)
    {
      player.movement.moving_right = true;
    }
    if(event.key.code == sf::Keyboard::W)
    {
      player.movement.moving_up = true;
    }
    if(event.key.code == sf::Keyboard::S)
    {
      player.movement.moving_down = true;
    }
  }

  if(event.type == sf::Event::KeyReleased)
  {
    if(event.key.code == sf::Keyboard::A)
    {
      player.movement.moving_left = false;
    }
    if(event.key.code == sf::Keyboard::D)
    {
      player.movement.moving_right = false;
    }
    if(event.key.code == sf::Keyboard::W)
    {
      player.movement.moving_up = false;
    }
    if(event.key.code == sf::Keyboard::S)
    {
      player.movement.moving_down = false;
    }
  }
}
