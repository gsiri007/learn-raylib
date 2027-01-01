#include <string>
#include <raylib.h>
// #include "Bird.h"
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
  Barrier barrier { window_height, 600, 75 };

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
  
    if (barrier.get_collision(bird))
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
      barrier.update(dt);
    }

    if (IsKeyPressed(KEY_SPACE) && state == GAME_STATE::stop)
    {
      bird.reset();
      barrier.reset();
      state = GAME_STATE::running;
    }

    // drawing
    BeginDrawing();

    ClearBackground(WHITE);

    barrier.draw();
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
