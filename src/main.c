#include "raylib.h"
#include "game.h"
int main(void) {
 SetConfigFlags(FLAG_WINDOW_RESIZABLE|FLAG_VSYNC_HINT);
 InitWindow(1280,720,"1337 NETRUNNERS"); SetTargetFPS(60);
 Game g; GameInit(&g);
 while(!WindowShouldClose()){GameUpdate(&g);BeginDrawing();ClearBackground((Color){4,7,14,255});GameDraw(&g);EndDrawing();}
 CloseWindow(); return 0;
}
