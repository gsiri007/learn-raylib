#include <raylib.h>

int main()
{
  const int windowHeight { 900 };
  const int windowWidth  { 900 };
  InitWindow(windowWidth, windowHeight, "Window");

  while(!WindowShouldClose())
  {
    BeginDrawing();
      ClearBackground(BLACK);
    EndDrawing();
  }
  
  CloseWindow();
  return 0;
}
