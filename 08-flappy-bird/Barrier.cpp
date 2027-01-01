#include "Barrier.h"

Barrier::Barrier( float window_height
                , float top_barrier_height
                , float gap)
 : top_rec           { 1000, 0, 40, top_barrier_height }
 , bottom_rec        { 1000
                     , top_barrier_height + gap
                     , 40
                     , window_height - top_barrier_height - gap }
 , speed             { 50 }
 , color             { DARKGREEN }
 , can_spawn_another { true }
{}

void Barrier::update(const float dt)
{
  top_rec.x    -= speed * dt;
  bottom_rec.x -= speed * dt;
  
  if (top_rec.x < -40)
  {
    reset();
  }
}

void Barrier::reset()
{
  top_rec.x = 1000;
  bottom_rec.x = 1000;
}

void Barrier::draw() const
{
  DrawRectangleRec(top_rec, color);
  DrawRectangleRec(bottom_rec, color);
}

bool Barrier::get_collision(const Bird& bird) const
{
  if (CheckCollisionRecs(bird.get_rec(), top_rec))
  {
     return true;
  } else if (CheckCollisionRecs(bird.get_rec(), bottom_rec))
  {
     return true;
  }

  return false;
}

bool Barrier::is_halfway(const int window_width)
{
    if (top_rec.x <= window_width / 2 && can_spawn_another)
    {
      can_spawn_another = false;
      return true;
    }

    return false;
}

bool Barrier::is_out_of_bounds()
{
  if(top_rec.x < -20)
    return true;

  return false;
}

