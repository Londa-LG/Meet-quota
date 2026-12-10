#include "Component.h"
#include <fstream>

// AssetManager
AssetManager asset_manager_generation()
{
  AssetManager am;

  am.tile_width = 16;
  am.tile_height = 16;
  am.total_tiles_v = 11;
  am.total_tiles_h = 12;

  am.font.loadFromFile("assets/font/pixelfy_sans.ttf");

  load_tiles(am,"assets/textures/world.png");
  load_characters(am,"assets/textures/character.png");

  return am;
}

void load_characters(AssetManager &am,std::string texture_name)
{
  am.character_texture.loadFromFile(texture_name);
  
  for(int y=0; y<(am.total_tiles_v * am.tile_height); y += am.tile_height)
  {
    for(int x=0; x<(am.total_tiles_h * am.tile_width);x += am.tile_width)
    {
      sf::IntRect sp = sf::IntRect(x,y,am.tile_width,am.tile_height);
      am.characters.push_back(sp);
    }
  }
}

void load_tiles(AssetManager &am,std::string texture_name)
{
  am.world_texture.loadFromFile(texture_name);
  
  for(int y=0; y<(am.total_tiles_v * am.tile_height); y += am.tile_height)
  {
    for(int x=0; x<(am.total_tiles_h * am.tile_width);x += am.tile_width)
    {
      sf::IntRect sp = sf::IntRect(x,y,am.tile_width,am.tile_height);
      am.tiles.push_back(sp);
    }
  }
}

// Bounding box
void update_box_position(BoundingBox &box,sf::Vector2f position)
{
  box.top = position.y;
  box.left = position.x;
  box.right = position.x + box.size.x;
  box.bottom = position.y + box.size.y;
}

bool collision_detection_box(BoundingBox b_box1,BoundingBox b_box2)
{
  if(b_box1.right < b_box2.left)
  {
    return false;
  }
  if(b_box1.left > b_box2.right)
  {
    return false;
  }
  if(b_box1.bottom < b_box2.top)
  {
    return false;
  }
  if(b_box1.top > b_box2.bottom)
  {
    return false;
  }

  return true;
}

bool collision_detection_point(BoundingBox b_box,sf::Vector2f point)
{
  if((b_box.left < point.x) && (b_box.right > point.x) && (b_box.top < point.y) && (b_box.bottom > point.y))
  {
    return true;
  }

  return false;
}

BoundingBox generate_bounding_box(sf::Vector2f position,sf::Vector2f size)
{
  BoundingBox b_box;

  b_box.size = size;
  b_box.top = position.y;
  b_box.left = position.x;
  b_box.right = position.x + size.x;
  b_box.bottom = position.y + size.y;

  b_box.sprite.setSize(size);
  b_box.sprite.setPosition(position);
  b_box.sprite.setOutlineThickness(2);
  b_box.sprite.setOutlineColor(sf::Color::Blue);
  b_box.sprite.setFillColor(sf::Color::Transparent);

  return b_box;
}

// Button
Button button_generate(AssetManager &am,std::string text,sf::Vector2f p_position,sf::Vector2f p_size)
{
  Button btn;

  btn.size = p_size;
  btn.position = p_position;

  btn.label.setFont(am.font);
  btn.label.setString(text);
  btn.label.setCharacterSize(18);
  btn.label.setFillColor(sf::Color::Black);
  btn.label.setPosition(btn.position.x + 10,btn.position.y - 2);

  btn.button.setSize(btn.size);
  btn.button.setPosition(btn.position);
  btn.button.setOutlineThickness(4);
  btn.button.setFillColor(sf::Color::Yellow);
  btn.button.setOutlineColor(sf::Color::Yellow);

  return btn;
}
bool button_detect_click(Button &btn,sf::RenderWindow &window)
{
  if(sf::Mouse::isButtonPressed(sf::Mouse::Left))
  {
    sf::Vector2f m_position = {sf::Mouse::getPosition(window).x/1.0f,sf::Mouse::getPosition(window).y/1.0f};

    if((m_position.x > btn.position.x) && (m_position.x < (btn.position.x + btn.size.x)) && (m_position.y > btn.position.y) && (m_position.y < (btn.position.y + btn.size.y)))
    {
      return true;
    }
  }

  return false;
}
void button_draw(Button &btn,sf::RenderWindow &window)
{
  window.draw(btn.button);
  window.draw(btn.label);
}

// World
Mapping mapping_generate(std::string numb,int column_index,int size,int row_index)
{
  Mapping m1;
  m1.column = column_index * size;
  m1.row = row_index * size;
  m1.id = std::stoi(numb);

  return m1;
}

Layer layer_init(std::string filename)
{
  Layer layer;
  layer.tile_size = 16;
  layer.total_rows = 11;
  layer.total_tiles = 132;
  layer.total_columns = 12;


  std::ifstream file(filename);
  std::string row,numb;
  int row_index = 0;
  int column_index = 0;
    

  while(file >> row)
  {
    int start = 0;
    for(int i=0; i<row.length(); i++)
    {
      if(row.at(i) == ',')
      {
        for(int j=start; j<i; j++)
        {
          numb += row.at(j);
        }

        layer.layer_tiles.push_back(mapping_generate(numb,column_index,layer.tile_size,row_index));

        numb.clear();
        start = i + 1;
        column_index++;
      }
    }
    row_index++;
    column_index = 0;
  }

  file.close();

  return layer;
}

void layer_detect_transform(int raw)
{
 /* For handling Tiled id system.
     Id's have rotaion incoded in them. */
  uint32_t rawGid = raw;

  bool flipH = (rawGid & 0x80000000) != 0;
  bool flipV = (rawGid & 0x40000000) != 0;
  bool flipD = (rawGid & 0x20000000) != 0;

  uint32_t tileGid = rawGid & 0x1FFFFFF;
}

int layer_remove_rotation(int raw)
{
  // Getting raw tile id
  uint32_t tileGid = raw & 0x1FFFFFFF;
  return tileGid;
}

void layer_draw(Layer &layer,sf::Texture &texture,std::vector<sf::IntRect> &tiles,sf::RenderWindow &window)
{
  int index;
  for(int i=0; i<layer.layer_tiles.size(); i++)
  {
    Mapping m = layer.layer_tiles[i];
    if((m.id >= 0) && (m.id < layer.total_tiles))
    {
      sf::Sprite tile;
      tile.setTexture(texture);
      tile.setColor(sf::Color::White);
      tile.setTextureRect(tiles[m.id]);
      tile.setPosition(m.column,m.row);
      window.draw(tile);
    }
    else if(m.id >= 0){
      int id = layer_remove_rotation(m.id);
      sf::Sprite tile;
      tile.setTexture(texture);
      tile.setTextureRect(tiles[id]);
      tile.setColor(sf::Color::White);
      tile.setPosition(m.column,m.row);
      window.draw(tile);
    }
  }
}
