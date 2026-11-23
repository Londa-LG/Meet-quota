#include <SFML/Graphics.hpp>
#include <vector>

struct AssetManager
{
  int tile_width = 16;
  int tile_height = 16;
  int total_tiles_v = 11;
  int total_tiles_h = 12;

  sf::Texture world_texture;
  sf::Texture character_texture;
  std::vector<sf::IntRect> tiles;
  std::vector<sf::IntRect> characters;
};

struct Movement
{
  bool running;
  bool walking;
  bool moving_up;
  bool moving_down;
  bool moving_left;
  bool moving_right;
};

struct Transform
{
  float maxVel;
  sf::Vector2f position;
  sf::Vector2f acceleration;
};

struct BoundingBox
{
  int top;
  int left;
  int right;
  int bottom;
  sf::Vector2f size;
  sf::RectangleShape sprite;
};

// AssetManager
AssetManager asset_manager_generation();
void load_tiles(AssetManager &am,std::string texture_name);
void load_characters(AssetManager &am,std::string texture_name);

// Bounding box
bool collision_detection_box(BoundingBox b_box1,BoundingBox b_box2);
bool collision_detection_point(BoundingBox b_box,sf::Vector2f point);
BoundingBox generate_bounding_box(sf::Vector2f poistion,sf::Vector2f size);
