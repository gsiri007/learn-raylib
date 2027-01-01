#include <string>
#include <array>
#include <vector>
#include <raylib.h>
#include <cstdlib>
#include <ctime>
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

  unsigned long score { 0 };

  Bird bird {};
  
  std::array<Barrier, 4> barriers 
  {
    Barrier { window_height, 600, 75 },
            { window_height, 200, 90 },
            { window_height, 400, 100 },
            { window_height, 340, 80 },
  };

  std::vector<Barrier> active_barriers {};

  std::srand(std::time(0));
  int indx { std::rand() % (int)barriers.size() };

  active_barriers.push_back(barriers[indx]);
  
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
  
    for (auto& b : active_barriers)
    {
      if (b.get_collision(bird))
      {
        state = GAME_STATE::stop;
      }
    }
    
    const float dt { GetFrameTime() };

    if (state == GAME_STATE::running)
    {
      score += dt * 100;

      if (IsKeyPressed(KEY_SPACE))
      {
        bird.fly();
      }

      bird.fall(dt, window_height);


      for (size_t i=0; i < active_barriers.size(); ++i)
      {
        active_barriers[i].update(dt);

        if (active_barriers[i].is_halfway(window_width))
        {
          indx = std::rand() % (int)barriers.size();
          active_barriers.push_back(barriers[indx]);
        }
      
        if (active_barriers[i].is_out_of_bounds())
        {
          active_barriers.erase(active_barriers.begin() + i);
        }
      }
    }

    if (IsKeyPressed(KEY_SPACE) && state == GAME_STATE::stop)
    {
      score = 0;
  
      bird.reset();
      
      for (auto& b : active_barriers)
        b.reset();

      state = GAME_STATE::running;
    }

    // drawing
    BeginDrawing();

    ClearBackground(WHITE);

    for (auto& b : active_barriers)
      b.draw();

    bird.draw();

    DrawText( std::to_string(score).c_str()
            , window_width - 100
            , 10
            , 18
            , GRAY );
   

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
