#include "ui.h"
void Panel(Rectangle r, Color edge){DrawRectangleRec(r,(Color){9,17,31,245});DrawRectangleLinesEx(r,1.4f,edge);DrawRectangle((int)r.x,(int)r.y,4,(int)r.height,edge);}
void Scanlines(void){for(int y=0;y<GetScreenHeight();y+=4)DrawRectangle(0,y,GetScreenWidth(),1,(Color){0,0,0,28});}
