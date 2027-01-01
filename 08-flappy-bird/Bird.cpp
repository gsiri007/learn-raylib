#include "Bird.h"

Bird::Bird()
  : rec           { 25, 450, 25, 25} 
  , falling_speed { 40 }
  , is_flying     { true }
  , color         { BLACK }
{}

void Bird::draw() const
{
  DrawRectangleRec(rec, color);
}

void Bird::toggle_freeze()
{
  is_flying = !is_flying;
}

void Bird::fly()
{
  if (is_flying)
  {
    rec.y -= 30;

    if (rec.y <= 0)
    {
      rec.y = 25;
    }

  }
}

void Bird::reset()
{
  rec.y = 450;
}

void Bird::fall(const float dt, const int window_height)
{
  if (is_flying)
  {
    rec.y += falling_speed * dt;
  }
  
  if (rec.y >= window_height - 25)
  {
    rec.y = window_height - 25;
  }
}
