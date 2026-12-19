#include <SFML/Graphics.hpp>
#include "Game.h"
#include <sstream>
#include <iostream>

// Start menu
Menu start_menu_generate(Game &game,AssetManager &am)
{
  Menu start;

  start.title.setFont(am.font);
  start.title.setString(game.title);
  start.title.setCharacterSize(40);
  start.title.setStyle(sf::Text::Bold);
  start.title.setFillColor(sf::Color::Black);
  start.title.setPosition((game.width/2 - 150),(game.height/2 - 50));

  start.start_ins.setFont(am.font);
  start.start_ins.setString("Click Enter to start");

  start.start_ins.setCharacterSize(20);
  start.start_ins.setFillColor(sf::Color::Black);
  start.start_ins.setPosition((game.width/2 - 100),(game.height - 200));

  return start;
}

void start_menu_update(bool flags[],sf::RenderWindow &window)
{
  if(flags[0])
  {
    window.setView(window.getDefaultView());
  }
}

void start_menu_event_handling(sf::Event &event,bool flags[])
{
  if(flags[0])
  {
    if(event.type == sf::Event::KeyPressed)
    {
      if(event.key.code == sf::Keyboard::Enter)
        {
          flags[1] = true;
          flags[0] = false;
        }
    }
  }
}

void start_menu_draw(bool flags[],Menu &start,sf::RenderWindow &window)
{
  if(flags[0])
  {
    window.draw(start.title);
    window.draw(start.start_ins);
  }
}

// Pause menu
Menu pause_menu_generate(Game &game,AssetManager &am)
{
  Menu pause;
  Button btn_quit, btn_continue;

  sf::Vector2f btn_size = {280,20};
  sf::Vector2f bg_size = {300,75};
  sf::Vector2f bg_position = {(game.width/2.0f - bg_size.x/2.0f),(game.height/2.0f - bg_size.y/2.0f)};

  pause.background.setSize(bg_size);
  pause.background.setOutlineThickness(4);
  pause.background.setPosition(bg_position);
  pause.background.setFillColor(sf::Color::Black);
  pause.background.setOutlineColor(sf::Color::Black);

  btn_quit = button_generate(am,"Quit game",{bg_position.x + 10,bg_position.y + 45},btn_size);
  btn_continue = button_generate(am,"Continue",{bg_position.x + 10,bg_position.y + 10},btn_size);

  pause.buttons.push_back(btn_quit);
  pause.buttons.push_back(btn_continue);

  return pause;
}

void pause_menu_handle_quit(sf::RenderWindow &window)
{
  window.close();
}

void pause_menu_handle_continue(bool flags[])
{
  flags[1] = true;
  flags[2] = false;
}

void pause_menu_draw(Menu &pause,sf::RenderWindow &window,bool flags[])
{
  if(flags[2])
  {
    window.draw(pause.background);
    for(int i=0;i<pause.buttons.size();i++)
    {
      button_draw(pause.buttons[i],window);
    }
  }
}

void pause_menu_update(sf::RenderWindow &window,bool flags[])
{
  if(flags[2])
  {
    window.setView(window.getDefaultView());
  }
}

void pause_menu_event_handling(Menu &pause,sf::Event &event,sf::RenderWindow &window,bool flags[])
{
  if(flags[2])
  {
    if(event.type == sf::Event::KeyPressed)
    {
      if(event.key.code == sf::Keyboard::Escape)
        {
          flags[1] = true;
          flags[2] = false;
        }
    }
    if(button_detect_click(pause.buttons[0],window))
    {
      pause_menu_handle_quit(window);
    }
    if(button_detect_click(pause.buttons[1],window))
    {
      pause_menu_handle_continue(flags);
    }
  }
}

// Gameplay
void gameplay_init(Game &game,sf::RenderWindow &window,AssetManager &am)
{
  std::stringstream ss;
  game.score = 0;
  game.layers[0] = layer_init("assets/layers/map_Ground.csv");
  game.layers[1] = layer_init("assets/layers/map_Trees.csv");
  dialog_box_load_dialog(game.d_box,"Hello there.\nWhat can I do for you?");

  game.camera_size = {320,320};
  ss << "Value: " << game.score;
  game.score_label.setFont(am.font);
  game.score_label.setString(ss.str());
  game.score_label.setCharacterSize(12);
  game.score_label.setFillColor(sf::Color::Black);
  game.camera.reset(sf::FloatRect(0,0,game.camera_size.x,game.camera_size.y));

  game.player = player_generation(am);
  game.actors.push_back(npc_generation(am,84,{50,90},{300,200}));
  
  game.items.push_back(axe_generate_default(am,{50,50}));
  game.items.push_back(wood_generate_default(am,{80,50}));
  game.items.push_back(coin_generate_default(am,{110,50}));
  game.items.push_back(knife_generate_default(am,{140,50}));
  game.items.push_back(shovel_generate_default(am,{170,50}));
  game.items.push_back(pickaxe_generate_default(am,{200,50}));
}

void gameplay_event_handling(Game &game,sf::Event &event,bool flags[])
{
  if((flags[1]) && (!flags[2]))
  {
    if(event.type == sf::Event::KeyPressed)
    {
      if(event.key.code == sf::Keyboard::Escape)
      {
        game.state_flags[2] = true;
      }
      if(event.key.code == sf::Keyboard::Space)
      {
        if(game.d_box.show == true)
        {
          dialog_box_turn_page(game.d_box);
        }
      }
      if(event.key.code == sf::Keyboard::A)
      {
        game.player.movement.moving_left = true;
      }
      if(event.key.code == sf::Keyboard::D)
      {
        game.player.movement.moving_right = true;
      }
      if(event.key.code == sf::Keyboard::W)
      {
        game.player.movement.moving_up = true;
      }
      if(event.key.code == sf::Keyboard::S)
      {
        game.player.movement.moving_down = true;
      }
    }

    if(event.type == sf::Event::KeyReleased)
    {
      if(event.key.code == sf::Keyboard::A)
      {
        game.player.movement.moving_left = false;
      }
      if(event.key.code == sf::Keyboard::D)
      {
        game.player.movement.moving_right = false;
      }
      if(event.key.code == sf::Keyboard::W)
      {
        game.player.movement.moving_up = false;
      }
      if(event.key.code == sf::Keyboard::S)
      {
        game.player.movement.moving_down = false;
      }
    }
  }
}

void handle_npc_collisions(Game &game)
{
  if(collision_detection_player(game.player,game.actors[0].b_box))
  {
    handle_collision_player_box(game.player,game.actors[0].b_box);
    start_dialog(game);
  }
}

void camera_detect_boarder(sf::View &camera,int window_width,int window_height)
{
  sf::Vector2f camera_size,camera_position,camera_center;

  camera_size = camera.getSize();
  camera_center = camera.getCenter();
  camera_position.x = camera_center.x - camera_size.x/2;
  camera_position.y = camera_center.y - camera_size.y/2;

  if((camera_center.x - camera_size.x/2) <= 0)
  {
    camera_center.x = camera_size.x/2;
  }
  if((camera_center.y - camera_size.y/2) <= 0)
  {
    camera_center.y = camera_size.y/2;
  }
  if((camera_center.x + camera_size.x/2) >= window_width)
  {
    camera_center.x = window_width - camera_size.x/2;
  }
  if((camera_center.y + camera_size.y/2) >= window_height)
  {
    camera_center.y = window_height - camera_size.y/2;
  }

  camera.setCenter(camera_center.x,camera_center.y);
}

void gameplay_update(Game &game,sf::RenderWindow &window,bool flags[])
{
  sf::Vector2f camera_pos = {game.player.sprite.getPosition().x,game.player.sprite.getPosition().y};
  if((flags[1]) && (!flags[2]))
  {

    player_movement(game.player);

    handle_npc_collisions(game);

    item_collection(game);
    dialog_box_update(game.d_box);

    game.camera.setCenter(camera_pos.x,camera_pos.y);
    camera_detect_boarder(game.camera,game.width,game.height);
    game.score_label.setPosition(game.camera.getCenter().x - 150, game.camera.getCenter().y - 160);

    game.d_box.text.setPosition(game.camera.getCenter().x - 147,game.camera.getCenter().y + 96);
    game.d_box.outline.setPosition(game.camera.getCenter().x - 158,game.camera.getCenter().y + 87);

    window.setView(game.camera);
    item_cleaning(game);
  }
}

void gameplay_draw(Game &game,AssetManager &am,sf::RenderWindow &window,bool flags[])
{
  if((flags[1]) && (!flags[2]))
  {
    layer_draw(game.layers[0],am.world_texture,am.tiles,window);
    layer_draw(game.layers[1],am.world_texture,am.tiles,window);
    for(int i=0;i<game.items.size();i++)
    {
      item_draw(game.items[i],window);
    }
    for(int i=0;i<game.actors.size();i++)
    {
      npc_draw(game.actors[i],window);
    }
    player_draw(game.player,window);
    npc_draw(game.actors[0],window);
    dialog_box_draw(game.d_box,window);
    window.draw(game.score_label);
  }
}

void item_cleaning(Game &game)
{
  std::vector<Entity> items;

  for(int i=0;i<game.items.size();i++)
  {
    if(!game.items[i].collected)
    {
      items.push_back(game.items[i]);
    }
  }

  game.items = items;
}

void item_collection(Game &game)
{
  std::stringstream ss;

  for(int i=0;i<game.items.size();i++)
  {
    if(collision_detection_player(game.player,game.items[i].b_box))
    {
      game.items[i].collected = true;
      game.score += game.items[i].value;

      ss << "Value: " << game.score;
      game.score_label.setString(ss.str());
    }
  }
}

// Dialog box
DialogBox dialog_box_generate(AssetManager &am)
{
  DialogBox d_box;
  
  d_box.wait = 0;
  d_box.show = false;
  d_box.font = am.font;
  d_box.page_index = 0;
  d_box.font_size = 12;
  d_box.turned_page = false;
  d_box.page_duration = 140;
  d_box.default_text = "...!\n...!\n...!\n...!";

  d_box.size = {316,70};
  d_box.position = {20,480};
  d_box.text_position = {30,490};

  d_box.text.setFont(am.font);
  d_box.text.setString(d_box.default_text);
  d_box.text.setFillColor(sf::Color::Black);
  d_box.text.setPosition(d_box.text_position);
  d_box.text.setCharacterSize(d_box.font_size);

  d_box.outline.setPosition(d_box.position);
  d_box.outline.setOutlineThickness(2);
  d_box.outline.setFillColor(sf::Color::White);
  d_box.outline.setSize(d_box.size);
  d_box.outline.setOutlineColor(sf::Color::Blue);

  return d_box;
}

void dialog_box_draw(DialogBox &d_box,sf::RenderWindow &window)
{
  if(d_box.show)
  {
    window.draw(d_box.outline);
    window.draw(d_box.text);
  }
}

void dialog_box_update(DialogBox &d_box)
{
  if(d_box.turned_page)
  {
    d_box.text.setString(d_box.dialog[d_box.page_index]);
    d_box.turned_page = false;
  }
}

void dialog_box_turn_page(DialogBox &d_box)
{
  d_box.page_index++;
  if(d_box.page_index < d_box.dialog.size())
  {
    d_box.turned_page = true;
  }
  else if(d_box.page_index >= d_box.dialog.size())
  {
    d_box.show = false;
    d_box.page_index = 0;
    d_box.text.setString(d_box.dialog[d_box.page_index]);
  }
}

void dialog_box_load_dialog(DialogBox &d_box,std::string p_dialog)
{
  int size = d_box.dialog.size();
  d_box.dialog.push_back(p_dialog);
  if(size == 0)
  {
    d_box.text.setString(d_box.dialog[d_box.page_index]);
  }
}

void start_dialog(Game &game)
{
  game.d_box.show = true;
}

// Game
void run(Game &game)
{
  while(game.window.isOpen())
  {
    sf::Event event;
    while(game.window.pollEvent(event))
    {
      if(event.type == sf::Event::Closed)
      {
        game.window.close();
      }

      start_menu_event_handling(event,game.state_flags);
      pause_menu_event_handling(game.menus[1],event,game.window,game.state_flags);
      gameplay_event_handling(game,event,game.state_flags);
    }

    start_menu_update(game.state_flags,game.window);
    pause_menu_update(game.window,game.state_flags);
    gameplay_update(game,game.window,game.state_flags);

    game.window.clear(sf::Color::White);
    gameplay_draw(game,game.am,game.window,game.state_flags);
    start_menu_draw(game.state_flags,game.menus[0],game.window);
    pause_menu_draw(game.menus[1],game.window,game.state_flags);
    game.window.display();
  }
}

void game_init(Game &game)
{
  game.width = 640;
  game.height = 640;
  game.frame_rate = 60;
  game.full_screen = false;
  game.title = "Meet Quota";

  game.window.create(sf::VideoMode(game.width,game.height),game.title);
  game.window.setFramerateLimit(game.frame_rate);

  game.state_flags[0] = true;
  game.state_flags[1] = false;
  game.state_flags[2] = false;

  game.am = asset_manager_generation();
  game.d_box = dialog_box_generate(game.am);
  game.menus[0] = start_menu_generate(game,game.am);
  game.menus[1] = pause_menu_generate(game,game.am);

  gameplay_init(game,game.window,game.am);
}

