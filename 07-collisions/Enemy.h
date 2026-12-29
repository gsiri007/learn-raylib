#include <raylib.h>

class Enemy 
{
  Rectangle rec;
  float     speed;
  Color     color;


public:
  Enemy();

  const Rectangle& get_rec()   const { return rec; }
  const Color&     get_color() const { return color; }

  void update(const float dt);
  void reset();
};

