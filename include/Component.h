#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

struct AssetManager
{
  int tile_width;
  int tile_height;
  int total_tiles_v;
  int total_tiles_h;

  sf::Font font;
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

struct Button
{
  sf::Text label;
  sf::Vector2f size;
  sf::Vector2f position;
  sf::RectangleShape button;
};

struct Mapping
{
  int id;
  int row;
  int column;
};

struct Layer
{
  int tile_size;
  int total_rows;
  int total_tiles;
  int total_columns;
  std::vector<Mapping> layer_tiles;
};

// AssetManager
AssetManager asset_manager_generation();
void load_tiles(AssetManager &am,std::string texture_name);
void load_characters(AssetManager &am,std::string texture_name);

// Bounding box
void update_box_position(BoundingBox &box,sf::Vector2f position);
bool collision_detection_box(BoundingBox b_box1,BoundingBox b_box2);
bool collision_detection_point(BoundingBox b_box,sf::Vector2f point);
BoundingBox generate_bounding_box(sf::Vector2f position,sf::Vector2f size);

// Button
Button button_generate_default();
Button button_generate(AssetManager &am,std::string text,sf::Vector2f p_position,sf::Vector2f p_size);
bool button_detect_click(Button &btn,sf::RenderWindow &window);
void button_draw(Button &btn,sf::RenderWindow &window);

// World 
Layer layer_init(std::string filename);

int layer_remove_rotation(int raw);
void layer_detect_transform(int raw);
void layer_draw(Layer &layer,sf::Texture &texture,std::vector<sf::IntRect> &tiles,sf::RenderWindow &window);
