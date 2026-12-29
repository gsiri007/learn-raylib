#include "Enemy.h"

Enemy::Enemy()
  : rec   {950, 350, 25, 200}
  , speed {100}
  , color {BLACK}
{}

void Enemy::update(const float dt)
{
  rec.x -= speed * dt;
  
  if (rec.x < -25)
     rec.x = 1025;
}
  
void Enemy::reset()
{
  rec.x = 950;
  rec.y = 350;
}
