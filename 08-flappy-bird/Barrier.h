#pragma once

#include <raylib.h>
#include "Bird.h"

class Barrier
{
  Rectangle top_rec;
  Rectangle bottom_rec;
  float     speed;
  Color     color;

public:
  Barrier(float window_height, float top_barrier_height, float gap);
  void update(const float dt);
  void reset();
  bool get_collision(const Bird& bird) const;
  void draw() const;
};

