#include "Component.h"

// AssetManager
AssetManager asset_manager_generation()
{
  AssetManager am;

  am.tile_width = 16;
  am.tile_height = 16;
  am.total_tiles_v = 11;
  am.total_tiles_h = 12;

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
