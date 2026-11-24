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
  bool state_flags[3]; // 0: start menu, 1: gameplay, 3: pause menu

  AssetManager am;
  std::string title;
  sf::RenderWindow window;
};

// Start menu
Menu start_menu_generate_default();
Menu start_menu_generate(Game &game,AssetManager &am);

void start_menu_update(Menu &start,bool flags[]);
void start_menu_event_handling(sf::Event &event,bool flags[]);
void start_menu_draw(Menu &start,sf::RenderWindow &window);

// Pause menu
Menu pause_menu_generate_default();
Menu pause_menu_generate(Game &game,AssetManager &am);

void pause_menu_handle_quit(sf::RenderWindow &window);
void pause_menu_handle_continue(Game &game,bool flags[]);
void pause_menu_draw(Menu &menu,sf::RenderWindow &window,bool flags[]);
void pause_menu_update(Menu &menu,sf::RenderWindow &window,bool flags[]);

// Game
void run(Game &game);
void game_init(Game &game);

