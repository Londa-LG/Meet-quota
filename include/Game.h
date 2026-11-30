#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Entity.h"

struct Menu
{
  bool full_screen;

  sf::Text title;
  sf::Text start_ins;
  std::vector<Button> buttons;
  sf::RectangleShape background;
};

struct Game
{
  // Score
  int score;
  sf::Text score_label;

  // Camera
  sf::View camera;
  sf::Vector2f camera_size = {240,280};

  // Menu
  Menu menus[2]; // 0: start, 1: pause

  // Gameplay
  std::vector<Entity> items;
  std::vector<Entity> actors;
  Entity player;

  // General
  int width;
  int height;
  int frame_rate;
  bool full_screen;
  bool state_flags[3]; // 0: start menu, 1: gameplay, 2: pause menu

  AssetManager am;
  std::string title;
  sf::RenderWindow window;
};

// Start menu
Menu start_menu_generate(Game &game,AssetManager &am);

void start_menu_draw(bool flags[],Menu &start,sf::RenderWindow &window);
void start_menu_update(bool flags[],sf::RenderWindow &window);
void start_menu_event_handling(sf::Event &event,bool flags[]);

// Pause menu
Menu pause_menu_generate(Game &game,AssetManager &am);

void pause_menu_handle_continue(bool flags[]);
void pause_menu_handle_quit(sf::RenderWindow &window);
void pause_menu_update(sf::RenderWindow &window,bool flags[]);
void pause_menu_draw(Menu &pause,sf::RenderWindow &window,bool flags[]);
void pause_menu_event_handling(Menu &pause,sf::Event &event,sf::RenderWindow &window,bool flags[]);

// Gameplay
void gameplay_init(Game &game,sf::RenderWindow &window,AssetManager &am);

void gameplay_event_handling(Game &game,sf::Event &event,bool flags[]);
void gameplay_update(Game &game,sf::RenderWindow &window,bool flags[]);
void gameplay_draw(Game &game,AssetManager &am,sf::RenderWindow &window,bool flags[]);

void item_cleaning(Game &game);
void item_collection(Game &game);

// Game
void run(Game &game);
void game_init(Game &game);

