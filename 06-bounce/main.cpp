#include <raylib.h>
#include <vector>
#include <string>
#include <format>

class Ball
{
  float   radius; 
  Vector2 position; 
  Vector2 speed; 
  Vector2 direction { 1, 1 }; 
  Color   color;

  std::vector<Vector2> path;

public: 
  Ball( float radius
      , const Vector2& position
      , const Vector2& speed
      , const Color& color )
   : radius   { radius }
   , position { position }
   , speed    { speed }
   , color    { color }
  {}

  void update(const float dt, const Vector2& windowDimensions)
  {
    const Vector2 prevPosition { position };
    path.push_back(prevPosition);

    // x = x_o + v_x * t
    position.x +=  speed.x * direction.x * dt;

    const float g { 9.8 };
    // v = u - gt
    speed.y    += g * direction.y * dt;
    position.y += speed.y * direction.y * dt;

    if (position.y >= (500 - radius))
    {
      position.y = prevPosition.y; 
      direction.y *= -1;
      speed.y *= 0.8;
    }
  }

  void draw() const
  {
    for (auto p : path)
    {
      DrawCircleV(p, 5, RED);
    }

    DrawCircleV(position, radius, color);

    DrawRectangleV({position.x - 500, 500}, {1000, 10}, WHITE);

    std::string positionStr = std::format( "x: {}\tv_x: {}\ny: {}\tv_y: {}"
                                         , (int) position.x
                                         , (int) speed.x
                                         , (int) position.y
                                         , (int) speed.y );

    DrawText( positionStr.c_str()
            , position.x - 180
            , position.y - 300
            , 18 
            , WHITE);

  }

  const Vector2& getPosition() const 
  {
    return position;
  }

}; 

int main()
{
  const Vector2 windowDimensions { 1000, 900 };
  InitWindow( windowDimensions.x
            , windowDimensions.y
            , "Bounce" );

  Ball ball { 25, { 100, 200 }, { 50, 0 }, WHITE };

  Camera2D camera {};
  camera.offset = { 500, 400 };
  camera.zoom   = 1;
  camera.target = {}; 

  while (!WindowShouldClose())
  {
    float dt = GetFrameTime();
    
    ball.update(dt, windowDimensions);
    camera.target = ball.getPosition();

    BeginDrawing();

      ClearBackground(BLACK);
      
      BeginMode2D(camera);
        ball.draw();
      EndMode2D();

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
