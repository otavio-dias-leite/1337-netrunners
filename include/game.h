#ifndef GAME_H
#define GAME_H
#include "raylib.h"
typedef enum { TITLE, OPTIONS, BACKGROUND, LOADOUT, DESKTOP, CAMERA, NETWORK } Screen;
typedef enum { CORP, ACADEMIC, CRIMINAL, CORP_POLICE, BG_COUNT } Origin;
typedef struct { Screen screen; Origin origin; int cursor, pc, cyber, implant; bool windows; char status[128]; } Game;
void GameInit(Game *g); void GameUpdate(Game *g); void GameDraw(Game *g);
#endif
