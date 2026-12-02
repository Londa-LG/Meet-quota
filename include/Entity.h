#pragma once
#include <SFML/Graphics.hpp>
#include "Component.h"

enum Entity_type { Player,Actor,Item };

struct Entity
{
  // Item
  bool collected;

  int value;
  int damage;
  int durability;
  int max_durability;

  // Actor
  sf::Vector2f path_end;
  sf::Vector2f path_start;
  sf::Vector2f destination;

  // Player
  bool moving;
  bool squashed;
  sf::Vector2f size;
  Movement movement;
  float movement_pix;
  Transform transform;
  sf::Vector2f position;
  float movement_seconds;

  // Common
  std::string name;
  Entity_type type;
  BoundingBox b_box;
  sf::Sprite sprite;
  std::string description;
};

// Actors
Entity npc_generation(AssetManager &am,int sprite_index,sf::Vector2f start,sf::Vector2f end);
void npc_movement(Entity &npc);
void npc_walk_to_destination(Entity &npc);
void npc_draw(Entity &npc,sf::RenderWindow &window);

// Player
Entity player_generation(AssetManager &am);
void player_movement(Entity &player);
void player_draw(Entity &player,sf::RenderWindow &window);
void player_walk_to_detination(Entity &player,sf::Vector2f destination);

bool collision_detection_player(Entity &player,BoundingBox b_box);
void handle_collision_player_box(Entity &player,BoundingBox b_box);

// Items
Entity axe_generate_default(AssetManager &am,sf::Vector2f position);
Entity wood_generate_default(AssetManager &am,sf::Vector2f position);
Entity coin_generate_default(AssetManager &am,sf::Vector2f position);
Entity knife_generate_default(AssetManager &am,sf::Vector2f position);
Entity shovel_generate_default(AssetManager &am,sf::Vector2f position);
Entity pickaxe_generate_default(AssetManager &am,sf::Vector2f position);
void item_draw(Entity &item,sf::RenderWindow &window);
