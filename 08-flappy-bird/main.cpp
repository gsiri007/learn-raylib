#include <string>
#include <array>
#include <raylib.h>
#include "Bird.h"
#include "Barrier.h"

int main()
{
  const int window_width  { 1000 };
  const int window_height { 900 };

  InitWindow(window_width, window_height, "Flappy Bird");

  enum class GAME_STATE
  {
    running,
    paused,
    stop
  };

  GAME_STATE state { GAME_STATE::running };

  Bird bird {};
  
  std::array<Barrier, 4> barriers 
  {
    Barrier 
    { window_height, 600, 75 },
    { window_height, 200, 90 },
    { window_height, 400, 100 },
    { window_height, 800, 80 },
  };

  while(!WindowShouldClose())
  {
    if (IsKeyPressed(KEY_ENTER))
    {
      if (state == GAME_STATE::running)
      {
        state = GAME_STATE::paused;
      } else 
      {
        state = GAME_STATE::running;
      }

      bird.toggle_freeze();
    }
  
    if (barriers[1].get_collision(bird))
    {
      state = GAME_STATE::stop;
    }
    
    const float dt { GetFrameTime() };

    if (state == GAME_STATE::running)
    {
      if (IsKeyPressed(KEY_SPACE))
      {
        bird.fly();
      }
      bird.fall(dt, window_height);
      barriers[1].update(dt);
    }

    if (IsKeyPressed(KEY_SPACE) && state == GAME_STATE::stop)
    {
      bird.reset();
      barriers[1].reset();
      state = GAME_STATE::running;
    }

    // drawing
    BeginDrawing();

    ClearBackground(WHITE);

    barriers[1].draw();
    bird.draw();

    if (state == GAME_STATE::paused)
    {
     std::string game_paused_str { "Game Paused" };
     int game_paused_len { MeasureText(game_paused_str.c_str(), 18) };

     DrawText( game_paused_str.c_str()
             , (window_width / 2) - (game_paused_len / 2)
             , window_height / 2
             , 18
             , GRAY );
    }

    if (state == GAME_STATE::stop)
    {
     std::string game_over_str { "Game Over" };
     int game_over_len { MeasureText(game_over_str.c_str(), 18) };

     DrawText( game_over_str.c_str()
             , (window_width / 2) - (game_over_len / 2)
             , window_height / 2
             , 18
             , GRAY );
    }
    
    EndDrawing();
  }
  
  CloseWindow();

  return 0;
}
