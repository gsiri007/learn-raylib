#include <raylib.h>

class Rect
{
  Vector2 size      { 50, 50 };
  Vector2 position  { 100, 100 };
  Vector2 speed     { 100, 100 };
  Vector2 direction { 0, 0 };
  Color   color     { WHITE };

public:
  Rect(){}

  const Vector2&  getSize()     const { return size; }
  const Vector2&  getPosition() const { return position; }
  const Color&    getColor()    const { return color; }

  void updateDirection(Vector2 newDirection)
  {
    direction = newDirection;
  }

  void update(float deltaTime, const Vector2& windowDimensions)
  {
    float xPrev { position.x };
    float yPrev { position.y };

    position.x += speed.x * direction.x * deltaTime;
    position.y += speed.y * direction.y * deltaTime;

    if (position.x >= (windowDimensions.x - size.x) || position.x <= 0 )
    {
      position.x = xPrev;
    }

    if (position.y >= (windowDimensions.y - size.y) || position.y <= 0 )
    {
      position.y = yPrev;
    }
  }
};

int main()
{
  const Vector2 windowDimensions { 900, 900 };
  InitWindow(windowDimensions.x, windowDimensions.y, "keyboard-control");


  Rect sprite {};

  while(!WindowShouldClose())
  {

    float dt = GetFrameTime();

    Vector2 newDirection {};

    if (IsKeyDown(KEY_RIGHT))
    {
      newDirection.x = 1;
    }

    if (IsKeyDown(KEY_LEFT))
    {
      newDirection.x = -1;
    }

    if (IsKeyDown(KEY_UP))
    {
      newDirection.y = -1;
    }

    if (IsKeyDown(KEY_DOWN))
    {
      newDirection.y = 1;
    }

    sprite.updateDirection(newDirection);
    sprite.update(dt, windowDimensions);

    BeginDrawing();
      ClearBackground(BLACK);
      DrawRectangleV( sprite.getPosition()
                    , sprite.getSize()
                    , sprite.getColor());  
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
