#pragma once
#include <raylib.h>
  
class Bird
{
  Rectangle rec;
  int       falling_speed;
  bool      is_flying;
  Color     color; 

public:
  Bird();
  void draw() const;
  void toggle_freeze();
  void fly();
  void reset();
  void fall(const float dt, const int window_height);
  const Rectangle& get_rec() const { return rec; }
};
