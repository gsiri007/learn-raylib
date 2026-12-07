#include <raylib.h>
#include <iostream>
#include <string>


class Circle
{
  float   radius;
  Vector2 position;
  Color   color;
  Vector2 speed { 50, 50 };
  Vector2 direction { 1, 1 };

  const Vector2 maxSpeed { 300 , 300 };
  const Vector2 minSpeed { 50, 50 };

public:
  Circle( float radius
        , float xPos
        , float yPos 
        , float xSpd
        , float ySpd
        , Color color)
      : radius{radius}, position{xPos, yPos}, color{color}, speed{xSpd, ySpd}
  {}

  const float&   getRadius()   const { return radius; }   
  const Vector2& getPosition() const { return position; } 
  const Vector2& getSpeed()    const { return speed; };
  const Color&   getColor()    const { return color; }    

  void speedUpX() 
  {
    if (speed.x >= maxSpeed.x) { return; };
    speed.x += 5;
  }

  void slowDownX() 
  {
    if (speed.x <= minSpeed.x) { return; };
    speed.x -= 5;
  }

  void speedUpY() 
  {
    if (speed.y >= maxSpeed.y) { return; };
    speed.y += 5;
  }

  void slowDownY() 
  {
    if (speed.y <= minSpeed.y) { return; };
    speed.y -= 5;
  }

  void move(const float deltaTime, float xMax, float yMax) 
  { position.x += speed.x * direction.x * deltaTime;
    position.y += speed.y * direction.y * deltaTime;

    if (position.x > (xMax - radius) || position.x < radius)
    {
      direction.x *= -1;
    }

    if (position.y > (yMax - radius) || position.y < radius)
    {
      direction.y *= -1;
    }
  }
};


int main()
{
  const int windowWidth  { 900 };
  const int windowHeight { 900 };
  InitWindow(windowWidth, windowHeight, "Drawing");
  SetTargetFPS(60);

  Circle circle { 50
                , 100.0f
                , 450.0f
                , 100
                , 100
                , YELLOW };


  while(!WindowShouldClose())
  {

    const float dt = GetFrameTime();

    if (IsKeyDown(KEY_UP))
    {
      circle.speedUpY();
    }

    if (IsKeyDown(KEY_DOWN))
    {
      circle.slowDownY();
    }

    if (IsKeyDown(KEY_RIGHT))
    {
      circle.speedUpX();
    }

    if (IsKeyDown(KEY_LEFT))
    {
      circle.slowDownX();
    }


    circle.move(dt, windowWidth, windowHeight);

    BeginDrawing();
      ClearBackground(BLACK);

      DrawFPS(10, 10);

      std::string xPositionStr = "x: " + std::to_string((int)circle.getPosition().x);
      DrawText( xPositionStr.c_str()
              , 10
              , 35
              , 16
              , WHITE);

      std::string yPositionStr = "y: " + std::to_string((int)circle.getPosition().y);
      DrawText( yPositionStr.c_str()
              , 10
              , 65
              , 16
              , WHITE);

      std::string speedStr = "speed: ("
                           + std::to_string((int)circle.getSpeed().x)
                           + " | "
                           + std::to_string((int)circle.getSpeed().y)
                           + ")";

      DrawText( speedStr.c_str()
              , 10
              , 90
              , 16
              , WHITE);

      DrawCircleV( circle.getPosition()
                 , circle.getRadius()
                 , circle.getColor());

    EndDrawing();
  }

  CloseWindow();
    
  return 0;
}
