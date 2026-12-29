#include <raylib.h>
#include "Player.h"

Player::Player()
  : rec     {50, 425, 25, 25}
  , speed   {0}
  , color   {BLACK}
  , state   {State::resting} 
  , ceiling {220}  
{}
  

void Player::jump()
{
  if (state == State::falling)
  {
    return;
  }

  state = State::jumping;
}

void Player::update(const float dt)
{
  if (state == State::jumping)
  {
    rec.y -= 100 * dt;
    if (rec.y <= ceiling)
      state = State::falling;
  }

  if (state == State::falling)
  {
    rec.y += 100 * dt;
    if (rec.y >= 425)
      state = State::resting;
  }
}

void Player::reset()
{
  rec.x = 50;
  rec.y = 425;
}
