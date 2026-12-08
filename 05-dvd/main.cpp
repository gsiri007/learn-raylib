#include <iostream>
#include <cstdlib>
#include <ctime>
#include <array>
#include <raylib.h>

class Sprite
{
  float   width;
  float   height;
  Vector2 position;
  float   speed;
  Vector2 direction;
  Color   color;

  void toggleColor()
  {
    std::array colors { RED, GREEN, BLUE, PINK, WHITE };

    std::srand(std::time(0));
    int randomColorIndex { std::rand() % (int)colors.size() };

    color = colors[randomColorIndex];
  }

public:
  Sprite( const float    width
        , const float    height
        , const Vector2& position
        , const float    speed
        , const Vector2& direction 
        , const Color&   color )
    : width{width}
    , height{height}
    , position{position}
    , speed{speed}
    , direction{direction}
    , color{color}
  {}

  const float  getPosX()  const  { return position.x; }
  const float  getPosY()  const  { return position.y; }
  const Color& getColor() const  { return color; }

  void update(const float deltaTime, const Vector2& windowDimensions)
  {
    const float xPrev { position.x };
    const float yPrev { position.y };

    position.x += speed * direction.x * deltaTime;
    position.y += speed * direction.y * deltaTime;

    if ( position.x >= (windowDimensions.x - width)
       || position.x <= 0) 
    {
      position.x = xPrev;
      direction.x *= -1;
      toggleColor();
    }

    if ( position.y >= (windowDimensions.y - height)
       || position.y <= 0) 
    {
      position.y = yPrev;
      direction.y *= -1;
      toggleColor();
    }
    
  }
};

int main()
{
  const Vector2 windowDimensions     { 900, 450 };
  const Vector2 halfWindowDimensions { windowDimensions.x / 2
                                     , windowDimensions.y / 2 };

  InitWindow( windowDimensions.x
            , windowDimensions.y 
            , "DVD" );

  SetTargetFPS(60);

  const Vector2 textDimensions { MeasureTextEx( GetFontDefault()
                                              , "DVD"
                                              , 18
                                              , 0 ) };

  Sprite dvd { textDimensions.x
             , textDimensions.y
             , halfWindowDimensions 
             , 100
             , { 1 , 1 } 
             , WHITE };


  while(!WindowShouldClose())
  {
    const float dt = GetFrameTime();

    dvd.update(dt, windowDimensions);

    BeginDrawing();

      ClearBackground(BLACK);
      DrawText( "DVD"
              , dvd.getPosX()
              , dvd.getPosY()
              , 18
              , dvd.getColor() );

    EndDrawing();
  }

  CloseWindow();

  return 0;
}
