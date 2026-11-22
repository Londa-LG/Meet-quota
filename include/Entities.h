#include <SFML/Graphics.hpp>

enum Entity_type { Player,Actor,Item };

struct Entity
{
  // Item
  bool collected;

  // Actor
  sf::Vector2f path_end;
  sf::Vector2f path_start;
  sf::Vector2f destination;

  // Player
  bool moving;
  bool squashed;
  sf::Vector2f size;
  Movement movement;
  Transform transform;
  sf::Vector2f position;
  float player_movement_pix;
  float player_movement_seconds;

  // Common
  std::string name;
  Entity_type type;
  BoundingBox b_box;
  sf::Sprite sprite;
  std::string description;
}
