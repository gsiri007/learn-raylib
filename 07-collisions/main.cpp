#include <raylib.h>
#include <string>
#include "Player.h"
#include "Enemy.h"

int main()
{
  const int window_width  { 1000 };
  const int window_height { 450 };
  InitWindow(window_width, window_height, "collisions");
  
  Player player {}; 
  Enemy  enemy  {};

  bool is_playing { true };

  unsigned long score { 0 };

  while(!WindowShouldClose())
  {

    if (is_playing) 
    {
      const float dt { GetFrameTime() };

      if (IsKeyPressed(KEY_SPACE))
      {
        player.jump();
      }
      
      player.update(dt);
      enemy.update(dt);
  
      if (CheckCollisionRecs(player.get_rec(), enemy.get_rec()))  
      {
        is_playing = false;
      }

     score += 1 * dt * 100;
  
    } else 
    {
      if (IsKeyPressed(KEY_SPACE))
      {
        score = 0;
        enemy.reset();
        player.reset();
        is_playing = true;
      }
    }


    BeginDrawing();

    ClearBackground(WHITE);

    DrawRectangleRec(player.get_rec(), player.get_color());
    DrawRectangleRec(enemy.get_rec(), enemy.get_color());

    DrawText( std::to_string(score).c_str()
            , window_width - 100
            , 10
            , 18
            , GRAY); 

    if (!is_playing)
    {
      std::string game_over_str {"Game Over"};

      const int game_over_width { MeasureText(game_over_str.c_str(), 18) };

      DrawText( game_over_str.c_str()
              , (window_width / 2) - (game_over_width / 2)
              , window_height / 2
              , 18
              , GRAY); 
    }

    EndDrawing();
  }

  CloseWindow();
  return 0;
}

