#include <raylib.h>

class Circle
{
  float   radius;
  Vector2 position;
  Color   color;

public:
  Circle(float radius, float xPos, float yPos, Color color)
    : radius{radius}, position{xPos, yPos}, color{color}
  {}

  float   getRadius()   { return radius; }
  Vector2 getPosition() { return position; }
  Color   getColor()    { return color; }
};


int main()
{
  const int windowWidth  { 900 };
  const int windowHeight { 900 };
  InitWindow(windowWidth, windowHeight, "Drawing");

  Circle circle { 50, 500, 500, YELLOW };

  while(!WindowShouldClose())
  {
    BeginDrawing();

      DrawCircleV( circle.getPosition()
                 , circle.getRadius()
                 , circle.getColor());

    EndDrawing();
  }

  CloseWindow();
    
  return 0;
}
