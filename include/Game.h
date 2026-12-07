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

struct DialogBox
{
  bool show;
  bool turned_page;

  int wait;
  int font_size;
  int page_index;
  int page_duration;

  sf::Font font;
  sf::Text text;
  std::string default_text;
  sf::RectangleShape outline;

  sf::Vector2f size;
  sf::Vector2f position;
  sf::Vector2f text_position;

  std::vector<std::string> dialog;
};

struct Game
{
  // Score
  int score;
  sf::Text score_label;

  // Camera
  sf::View camera;
  sf::Vector2f camera_size;

  // Menu
  Menu menus[2]; // 0: start, 1: pause

  // Gameplay
  std::vector<Entity> items;
  std::vector<Entity> actors;

  DialogBox d_box;

  Entity player;
  Entity collector;

  // World
  Layer layers[3]; // 0: ground, 1: objects, 3: character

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

// Dialog box
DialogBox dialog_box_generate(AssetManager &am);

void dialog_box_update(DialogBox &d_box);
void dialog_box_turn_page(DialogBox &d_box);
void dialog_box_draw(DialogBox &d_box,sf::RenderWindow &window);
void dialog_box_load_dialog(DialogBox &d_box,std::string p_dialog);

void start_dialog(Game &game,DialogBox &d_box,Entity &npc,sf::RenderWindow &window);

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

