#include "Entity.h"
#include <math.h>

// Actors
Entity npc_generation(AssetManager &am,int sprite_index,sf::Vector2f start,sf::Vector2f end)
{
  Entity npc;
  npc.movement_pix = 4;
  npc.movement_seconds = 8;
  npc.movement = {false,false,false,false,false,false};
  npc.path_start = start;
  npc.path_end = end;


  // Generate transform
  npc.transform.position = npc.path_start;
  npc.transform.maxVel = npc.movement_pix / (0.5 * npc.movement_seconds);
  npc.transform.acceleration.x = pow(npc.transform.maxVel,2) / (2 * npc.movement_pix);
  npc.transform.acceleration.y = pow(npc.transform.maxVel,2) / (2 * npc.movement_pix);

  // Generate bounds
  npc.b_box = generate_bounding_box(npc.transform.position,{16,16});

  // Destination
  npc.destination = npc.path_end;

  // Assign sprite
  npc.sprite.setTexture(am.character_texture);
  npc.sprite.setTextureRect(am.characters[sprite_index]);
  npc.sprite.setPosition(npc.path_start);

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

void npc_walk_to_destination(Entity &npc)
{
  if((npc.destination.y > npc.sprite.getPosition().y) && ((npc.destination.y - npc.sprite.getPosition().y) >= npc.transform.acceleration.y))
  {
    npc.transform.position.y += npc.transform.acceleration.y;
    npc.sprite.setPosition(npc.transform.position);
    update_box_position(npc.b_box,npc.transform.position);

    return;
  }
  else if(npc.destination.y < npc.sprite.getPosition().y && ((npc.sprite.getPosition().y - npc.destination.y) >= npc.transform.acceleration.y))
  {
    npc.transform.position.y -= npc.transform.acceleration.y;
    npc.sprite.setPosition(npc.transform.position);
    update_box_position(npc.b_box,npc.transform.position);
    return;
  }
  
  if(npc.destination.x > npc.sprite.getPosition().x && ((npc.destination.x - npc.sprite.getPosition().x) >= npc.transform.acceleration.x))
  {
    npc.transform.position.x += npc.transform.acceleration.x;
    npc.sprite.setPosition(npc.transform.position);
    update_box_position(npc.b_box,npc.transform.position);
    return;
  }
  else if(npc.destination.x < npc.sprite.getPosition().x && ((npc.sprite.getPosition().x - npc.destination.x) >= npc.transform.acceleration.x))
  {
    npc.transform.position.x -= npc.transform.acceleration.x;
    npc.sprite.setPosition(npc.transform.position);
    update_box_position(npc.b_box,npc.transform.position);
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
  player.size = {16,16};
  player.movement_pix = 4;
  player.movement_seconds = 2;
  player.movement = {false,false,false,false,false,false};

  // Generate transform
  player.transform.position = {20,20};
  player.transform.maxVel = player.movement_pix / (0.5 * player.movement_seconds);
  player.transform.acceleration.x = pow(player.transform.maxVel,2) / (2 * player.movement_pix);
  player.transform.acceleration.y = pow(player.transform.maxVel,2) / (2 * player.movement_pix);

  // Generate bounding box
  player.b_box = generate_bounding_box(player.position,player.size);

  // Assign sprite
  player.sprite.setTexture(am.character_texture);
  player.sprite.setTextureRect(am.characters[85]);
  player.sprite.setColor(sf::Color::White);
  player.sprite.setPosition(player.transform.position);

  return player;
}

void player_movement(Entity &player)
{
  int new_position,max_width,max_height;
  max_width = 640;
  max_height = 640;

  if((player.movement.moving_left) && (player.movement.moving_up == false) && (player.movement.moving_down == false))
  {
    new_position = player.transform.position.x - player.transform.acceleration.x;

    if((new_position > 0) && ((new_position + 16) < max_width))
    {
      player.transform.position.x = new_position;
      player.sprite.setPosition(player.transform.position);
      update_box_position(player.b_box,player.transform.position);
    }
  }
  else if((player.movement.moving_right) && (player.movement.moving_up == false) && (player.movement.moving_down == false))
  {
    new_position = player.transform.position.x + player.transform.acceleration.x;

    if((new_position > 0) && ((new_position + 16) < max_width))
    {
      player.transform.position.x = new_position;
      player.sprite.setPosition(player.transform.position);
      update_box_position(player.b_box,player.transform.position);
    }
  }

  if((player.movement.moving_up) && (player.movement.moving_left == false) && (player.movement.moving_right == false))
  {
    new_position = player.transform.position.y - player.transform.acceleration.y;

    if((new_position > 0) && ((new_position + 16) < max_height))
    {
      player.transform.position.y = new_position;
      player.sprite.setPosition(player.transform.position);
      update_box_position(player.b_box,player.transform.position);
    }
  }
  else if((player.movement.moving_down) && (player.movement.moving_left == false) && (player.movement.moving_right == false))
  {
    new_position = player.transform.position.y + player.transform.acceleration.y;
    
    if((new_position > 0) && ((new_position + 16) < max_height))
    {
      player.transform.position.y = new_position;
      player.sprite.setPosition(player.transform.position);
      update_box_position(player.b_box,player.transform.position);
    }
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
    update_box_position(player.b_box,player.transform.position);

    return;
  }
  else if(destination.y < player.sprite.getPosition().y && ((player.sprite.getPosition().y - destination.y) >= player.transform.acceleration.y))
  {
    player.transform.position.y -= player.transform.acceleration.y;
    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
    return;
  }
  
  if(destination.x > player.sprite.getPosition().x && ((destination.x - player.sprite.getPosition().x) >= player.transform.acceleration.x))
  {
    player.transform.position.x += player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
    return;
  }
  else if(destination.x < player.sprite.getPosition().x && ((player.sprite.getPosition().x - destination.x) >= player.transform.acceleration.x))
  {
    player.transform.position.x -= player.transform.acceleration.x;
    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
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
    update_box_position(player.b_box,player.transform.position);
  }
  if((player.movement.moving_right) && (b_box.left < p_right))
  {
    player.transform.position.x = b_box.left - 1 - player.size.x;

    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
  }
  if((player.movement.moving_up) && (b_box.bottom > p_top))
  {
    player.transform.position.y = b_box.bottom + 1;

    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
  }
  if((player.movement.moving_down) && (b_box.top < p_bottom))
  {
    player.transform.position.y = b_box.top - 1 - player.size.y;

    player.sprite.setPosition(player.transform.position);
    update_box_position(player.b_box,player.transform.position);
  }
}

// Items
void item_draw(Entity &item,sf::RenderWindow &window)
{
  if(!item.collected)
  {
    window.draw(item.sprite);
  }
}

Entity axe_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity axe;
  axe.value = 5;
  axe.damage = 5;
  axe.durability = 60;
  axe.name = "A iron axe";
  axe.collected = false;
  axe.description = "It's an iron axe use it to cut wood";

  axe.type = Entity_type::Item;
  axe.sprite.setTexture(am.world_texture); 
  axe.sprite.setTextureRect(am.tiles[127]);
  axe.sprite.setPosition(position);
  axe.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return axe;
}

Entity wood_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity wood;
  wood.value = 1;
  wood.name = "Log";
  wood.collected = false;
  wood.type = Entity_type::Item;
  wood.description = "A log, from a tree.";

  wood.sprite.setTexture(am.world_texture);
  wood.sprite.setTextureRect(am.tiles[106]);
  wood.sprite.setPosition(position);
  wood.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return wood;
}

Entity coin_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity coin;
  coin.value = 10;
  coin.collected = false;
  coin.name = "Gold coin";
  coin.type = Entity_type::Item;
  coin.description = "A gold coin used as local currency";

  coin.sprite.setTexture(am.world_texture); 
  coin.sprite.setTextureRect(am.tiles[93]);
  coin.sprite.setPosition(position);
  coin.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return coin;
}

Entity knife_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity knife;
  knife.value = 3;
  knife.collected = false;
  knife.name = "Small knife";
  knife.type = Entity_type::Item;
  knife.description = "It's a small knife";

  knife.sprite.setTexture(am.character_texture); 
  knife.sprite.setTextureRect(am.tiles[103]);
  knife.sprite.setPosition(position);
  knife.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return knife;
}

Entity shovel_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity shovel;
  shovel.value = 4;
  shovel.collected = false;
  shovel.name = "Shovel";
  shovel.type = Entity_type::Item;
  shovel.description = "It's a shovel.";

  shovel.sprite.setTexture(am.world_texture); 
  shovel.sprite.setTextureRect(am.tiles[128]);
  shovel.sprite.setPosition(position);
  shovel.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return shovel;
}

Entity pickaxe_generate_default(AssetManager &am,sf::Vector2f position)
{
  Entity pickaxe;
  pickaxe.value = 6;
  pickaxe.collected = false;
  pickaxe.name = "Shovel";
  pickaxe.type = Entity_type::Item;
  pickaxe.description = "It's a pickaxe.";

  pickaxe.sprite.setTexture(am.world_texture); 
  pickaxe.sprite.setTextureRect(am.tiles[115]);
  pickaxe.sprite.setPosition(position);
  pickaxe.b_box = generate_bounding_box(sf::Vector2f(position.x,position.y),sf::Vector2f(16,16));

  return pickaxe;
}
