#include "Component.h"

// AssetManager
AssetManager asset_manager_generation()
{
}

void load_tiles(AssetManager &am,std::string texture_name)
{
  am.character_texture.loadFromFile(texture_name);
  
  for(int y=0; y<(am.totalTilesV * am.tileHeight); y += am.tileHeight)
  {
    for(int x=0; x<(am.totalTilesH * am.tileWidth);x += am.tileWidth)
    {
      sf::IntRect sp = sf::IntRect(x,y,am.tileWidth,am.tileHeight);
      am.characters.push_back(sp);
    }
  }
}

void load_characters(AssetManager &am,std::stringg texture_name)
{
  am.world_texture.loadFromFile(texture_name);
  
  for(int y=0; y<(am.totalTilesV * am.tileHeight); y += am.tileHeight)
  {
    for(int x=0; x<(am.totalTilesH * am.tileWidth);x += am.tileWidth)
    {
      sf::IntRect sp = sf::IntRect(x,y,am.tileWidth,am.tileHeight);
      am.tiles.push_back(sp);
    }
  }
}

// Bounding box
bool collision_detection_box(BoundingBox b_box1,BounidngBox b_box2)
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

BoundingBox generate_bounding_box(sf::Vector2f poistion,sf::Vector2f size)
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
