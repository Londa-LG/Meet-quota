#include "Entity.h"
#include <math.h>

// Actors
Entity npc_generation(AssetManager &am,int sprite_index,sf::Vector2f start,sf::Vector2f end)
{
  Entity npc;
  npc.movement = {false,false,false,false,false,false};
  npc.path_start = start;
  npc.path_end = end;

  // Generate transform
  npc.transform.position = npc.path_start;
  npc.transform.maxVel = npc.movement_pix / (0.5 * npc.movement_seconds);
  npc.transform.acceleration.x = pow(npc.transform.maxVel,2) / (2 * npc.movement_pix);
  npc.transform.acceleration.y = pow(npc.transform.maxVel,2) / (2 * npc.movement_pix);

  // Destination
  npc.destination = npc.path_end;

  // Assign sprite
  npc.sprite.setTexture(am.character_texture);
  npc.sprite.setTextureRect(am.characters[sprite_index]);
  npc.sprite.setPosition(npc.path_start);
  npc.sprite.scale(2,2);

  return npc;
}

void npc_movement(Entity &npc)
{
  if((npc.destination.y == npc.sprite.getPosition().y) && (npc.destination.x == npc.sprite.getPosition().x) && (npc.destination.y == npc.path_end.y) && (npc.destination.x == npc.path_end.x))
  {
    npc.destination = npc.path_start;
  }
  else if((npc.destination.y == npc.sprite.getPosition().y) && (npc.destination.x == npc.sprite.getPosition().x) && (npc.destination.y == npc.path_start.y) && (npc.destination.x == npc.path_start.x))
  {
    npc.destination = npc.path_end;
  }
}

void npc_walk_to_detination(Entity &npc)
{
  if((npc.destination.y > npc.sprite.getPosition().y) && ((npc.destination.y - npc.sprite.getPosition().y) >= npc.transform.acceleration.y))
  {
    npc.transform.position.y += npc.transform.acceleration.y;
    npc.sprite.setPosition(npc.transform.position);

    return;
  }
  else if(npc.destination.y < npc.sprite.getPosition().y && ((npc.sprite.getPosition().y - npc.destination.y) >= npc.transform.acceleration.y))
  {
    npc.transform.position.y -= npc.transform.acceleration.y;
    npc.sprite.setPosition(npc.transform.position);
    return;
  }
  
  if(npc.destination.x > npc.sprite.getPosition().x && ((npc.destination.x - npc.sprite.getPosition().x) >= npc.transform.acceleration.x))
  {
    npc.transform.position.x += npc.transform.acceleration.x;
    npc.sprite.setPosition(npc.transform.position);
    return;
  }
  else if(npc.destination.x < npc.sprite.getPosition().x && ((npc.sprite.getPosition().x - npc.destination.x) >= npc.transform.acceleration.x))
  {
    npc.transform.position.x -= npc.transform.acceleration.x;
    npc.sprite.setPosition(npc.transform.position);
    return;
  }
}

void npc_draw(Entity &npc,sf::RenderWindow &window)
{
  window.draw(npc.sprite);
}

// Player
Entity player_generation(AssetManager &am)
{
  Entity player;
  player.movement = {false,false,false,false,false,false};
  player.size = {16,16};

  // Generate transform
  player.transform.position = {400,300};
  player.transform.maxVel = player.movement_pix / (0.5 * player.movement_seconds);
  player.transform.acceleration.x = pow(player.transform.maxVel,2) / (2 * player.movement_pix);
  player.transform.acceleration.y = pow(player.transform.maxVel,2) / (2 * player.movement_pix);

  // Assign sprite
  player.sprite.setTexture(am.character_texture);
  player.sprite.setTextureRect(am.characters[85]);
  player.sprite.setColor(sf::Color::White);
  player.sprite.setPosition(player.transform.position);

  return player;
}

void player_movement(Entity &player)
{
  if((player.movement.moving_left) && (player.movement.moving_up == false) && (player.movement.moving_down == false))
  {
    player.transform.position.x -= player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
  }
  else if((player.movement.moving_right) && (player.movement.moving_up == false) && (player.movement.moving_down == false))
  {
    player.transform.position.x += player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
  }

  if((player.movement.moving_up) && (player.movement.moving_left == false) && (player.movement.moving_right == false))
  {
    player.transform.position.y -= player.transform.acceleration.y;
    player.sprite.setPosition(player.transform.position);
  }
  else if((player.movement.moving_down) && (player.movement.moving_left == false) && (player.movement.moving_right == false))
  {
    player.transform.position.y += player.transform.acceleration.y;
    player.sprite.setPosition(player.transform.position);
  }
}

void player_draw(Entity &player,sf::RenderWindow &window)
{
  window.draw(player.sprite);
}

void player_walk_to_detination(Entity &player,sf::Vector2f destination)
{
  if((destination.y > player.sprite.getPosition().y) && ((destination.y - player.sprite.getPosition().y) >= player.transform.acceleration.y))
  {
    player.transform.position.y += player.transform.acceleration.y;
    player.sprite.setPosition(player.transform.position);

    return;
  }
  else if(destination.y < player.sprite.getPosition().y && ((player.sprite.getPosition().y - destination.y) >= player.transform.acceleration.y))
  {
    player.transform.position.y -= player.transform.acceleration.y;
    player.sprite.setPosition(player.transform.position);
    return;
  }
  
  if(destination.x > player.sprite.getPosition().x && ((destination.x - player.sprite.getPosition().x) >= player.transform.acceleration.x))
  {
    player.transform.position.x += player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
    return;
  }
  else if(destination.x < player.sprite.getPosition().x && ((player.sprite.getPosition().x - destination.x) >= player.transform.acceleration.x))
  {
    player.transform.position.x -= player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
    return;
  }
}

bool collision_detection_player(Entity &player,BoundingBox b_box)
{
  float p_top = player.transform.position.y;
  float p_left = player.transform.position.x;
  float p_right = player.transform.position.x + player.size.x;
  float p_bottom = player.transform.position.y + player.size.y;


  if(p_right < b_box.left)
  {
    return false;
  }
  if(p_left > b_box.right)
  {
    return false;
  }
  if(p_bottom < b_box.top)
  {
    return false;
  }
  if(p_top > b_box.bottom)
  {
    return false;
  }

  return true;
}

void handle_collision_player_box(Entity &player,BoundingBox b_box)
{
  float p_top = player.transform.position.y;
  float p_left = player.transform.position.x;
  float p_right = player.transform.position.x + player.size.x;
  float p_bottom = player.transform.position.y + player.size.y;

  if((player.movement.moving_left) && (b_box.right > p_left))
  {
    player.transform.position.x = b_box.right + 1;
    player.sprite.setPosition(player.transform.position);
  }
  if((player.movement.moving_right) && (b_box.left < p_right))
  {
    player.transform.position.x = b_box.left - 1 - player.size.x;
    player.sprite.setPosition(player.transform.position);
  }
  if((player.movement.moving_up) && (b_box.bottom > p_top))
  {
    player.transform.position.y = b_box.bottom + 1;
    player.sprite.setPosition(player.transform.position);
  }
  if((player.movement.moving_down) && (b_box.top < p_bottom))
  {
    player.transform.position.y = b_box.top - 1 - player.size.y;
    player.sprite.setPosition(player.transform.position);
  }
}

// Items
/*
Entity axe_generate_default(AssetManager &am,sf::Vector2f position);
Entity wood_generate_default(AssetManager &am,sf::Vector2f position);
Entity coin_generate_default(AssetManager &am,sf::Vector2f position);
Entity knife_generate_default(AssetManager &am,sf::Vector2f position);
Entity shover_generate_default(AssetManager &am,sf::Vector2f position);
Entity pickaxe_generate_default(AssetManager &am,sf::Vector2f position);
*/
