#include "game.h"
#include "ui.h"
#include <stdio.h>
#include <string.h>
#define CYN (Color){65,220,255,255}
#define BLU (Color){35,125,255,255}
#define WHT (Color){225,238,250,255}
#define MUT (Color){105,130,155,255}
static const char *origins[]={"CORPORATE HEIR","ACADEMIC","CRIMINAL","PRIVATE-CORP POLICE"};
static const char *desc[]={"Money, access and inherited enemies.","Research credentials and university contacts.","Underworld debts, street contacts and improvised gear.","Tactical training and private security access."};
static const char *pcs[4][3]={{"AURELIA X9","VAULTBOOK","HOME NODE"},{"LAB STATION","FIELD LAPTOP","CAMPUS TERMINAL"},{"SCRAPBOX","GHOSTBOOK","BURNER RIG"},{"MILITEC ISSUE","TACTICAL PAD","FORENSIC RIG"}};
static const char *cybers[4][3]={{"LUX SIM","EXEC GRID","GILDED ROOM"},{"THESIS LAB","ARCHIVE SEA","OPEN SANDBOX"},{"BACK ALLEY","GHOST MARKET","DEEP TUNNEL"},{"MILITEC GRID","BLUE WATCH","EVIDENCE VAULT"}};
static const char *implants[4][3]={{"OPTIC HUD","MEMORY ASSIST","NEURAL LINK"},{"FOCUS LENS","COGNITIVE BUFFER","NEURAL LINK"},{"REFLEX PATCH","GHOST ID","OPTIC HUD"},{"TACTICAL EYE","BIOMETRIC KEY","REFLEX PATCH"}};
static const char *apps[]={"MESSAGES  // contracts, missions, contacts","BROWSER   // public net and search","DARKNET   // hidden services and markets","TERMINAL  // fictional OS shell","CAMERAS   // CCTV, drones, police feeds","CITY MAP  // districts and network nodes","SOCIAL    // rumors, reputation, traces"};
static void header(const char *s){DrawText("1337  / /  N E T R U N N E R S",42,25,23,CYN);DrawText(s,44,59,12,MUT);DrawLine(42,86,GetScreenWidth()-42,86,BLU);}
static void button(const char *s,int y,bool on){Rectangle r={GetScreenWidth()/2.0f-210,(float)y,420,48};Panel(r,on?CYN:(Color){35,65,95,255});DrawText(s,(int)r.x+22,y+14,18,on?WHT:MUT);if(on)DrawText(">",(int)r.x+390,y+14,18,CYN);}
static void move(Game *g,int n){if(IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S))g->cursor=(g->cursor+1)%n;if(IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W))g->cursor=(g->cursor+n-1)%n;}
void GameInit(Game *g){memset(g,0,sizeof(*g));g->screen=TITLE;strcpy(g->status,"SYSTEM READY // WAITING FOR RUNNER");}
void GameUpdate(Game *g){
 if(g->screen==TITLE){move(g,4);if(IsKeyPressed(KEY_ENTER)){if(g->cursor==0)g->screen=DESKTOP;if(g->cursor==1){g->screen=BACKGROUND;g->cursor=0;}if(g->cursor==2){g->screen=OPTIONS;g->cursor=0;}if(g->cursor==3)strcpy(g->status,"CLOSE THE WINDOW TO EXIT");}}
 else if(g->screen==OPTIONS){move(g,3);if((IsKeyPressed(KEY_LEFT)||IsKeyPressed(KEY_RIGHT))&&g->cursor==0)g->windows=!g->windows;if(IsKeyPressed(KEY_ENTER)&&g->cursor==2){g->screen=NETWORK;g->cursor=0;}else if(IsKeyPressed(KEY_ESCAPE)||IsKeyPressed(KEY_ENTER)){g->screen=TITLE;g->cursor=0;}}
 else if(g->screen==NETWORK){move(g,3);if(IsKeyPressed(KEY_ENTER)){if(g->cursor==0)strcpy(g->status,"MATCHMAKING NEEDS SIGNALING SERVER + WEBRTC");if(g->cursor==1)strcpy(g->status,"CITY: NIGHT CITY // DEMO LOBBY");if(g->cursor==2){g->screen=OPTIONS;g->cursor=2;}}if(IsKeyPressed(KEY_ESCAPE)){g->screen=OPTIONS;g->cursor=2;}}
 else if(g->screen==BACKGROUND){move(g,4);if(IsKeyPressed(KEY_ENTER)){g->origin=(Origin)g->cursor;g->screen=LOADOUT;g->cursor=0;}if(IsKeyPressed(KEY_ESCAPE)){g->screen=TITLE;g->cursor=0;}}
 else if(g->screen==LOADOUT){move(g,3);int d=IsKeyPressed(KEY_RIGHT)?1:IsKeyPressed(KEY_LEFT)?2:0;if(d){if(g->cursor==0)g->pc=(g->pc+d)%3;if(g->cursor==1)g->cyber=(g->cyber+d)%3;if(g->cursor==2)g->implant=(g->implant+d)%3;}if(IsKeyPressed(KEY_ENTER)){g->screen=DESKTOP;g->cursor=0;}if(IsKeyPressed(KEY_ESCAPE)){g->screen=BACKGROUND;g->cursor=g->origin;}}
 else if(g->screen==DESKTOP){move(g,7);if(IsKeyPressed(KEY_ENTER)){if(g->cursor==4)g->screen=CAMERA;else snprintf(g->status,sizeof(g->status),"APP OPENED // %s // PROTOTYPE",apps[g->cursor]);}if(IsKeyPressed(KEY_ESCAPE)){g->screen=TITLE;g->cursor=0;}}
 else if(g->screen==CAMERA&&(IsKeyPressed(KEY_ESCAPE)||IsKeyPressed(KEY_TAB)))g->screen=DESKTOP;
}
void GameDraw(Game *g){
 int w=GetScreenWidth(),h=GetScreenHeight();
 if(g->screen==TITLE){header("BOOT SEQUENCE // CITY NETWORK");DrawText("THE CITY IS A MACHINE.",w/2-270,150,34,WHT);DrawText("YOU ARE THE GHOST IN ITS WIRES.",w/2-270,197,22,CYN);DrawText("A CYBERPUNK NETRUNNER RPG",w/2-270,237,14,MUT);const char *m[]={"CONTINUE","NEW GAME","OPTIONS","QUIT GAME"};for(int i=0;i<4;i++)button(m[i],310+i*58,g->cursor==i);}
 else if(g->screen==OPTIONS){header("SYSTEM SETTINGS");DrawText("OPTIONS // LOCAL PROFILE",100,135,22,WHT);const char *m[]={"FICTIONAL OS PROFILE","DISPLAY MODE","CONNECT OTHER CITIES"};for(int i=0;i<3;i++)button(m[i],205+i*75,g->cursor==i);DrawText(g->windows?"NIGHTOS / WINDOWS-LIKE":"NIGHTLINUX / LINUX-LIKE",w/2+225,220,13,CYN);}
 else if(g->screen==NETWORK){header("GLOBAL NET // CITY MATCHMAKING");DrawText("FIND OTHER RUNNERS AND CONNECT TO THEIR CITY.",100,140,20,WHT);const char *m[]={"FIND RUNNERS","CITY: NIGHT CITY","BACK"};for(int i=0;i<3;i++)button(m[i],220+i*70,g->cursor==i);DrawText(g->status,100,h-55,13,CYN);DrawText("P2P IS NOT ACTIVE UNTIL SIGNALING + WEBRTC ARE IMPLEMENTED",100,h-85,12,MUT);}
 else if(g->screen==BACKGROUND){header("CHARACTER CREATION // BACKGROUND");for(int i=0;i<4;i++){int y=155+i*112;Panel((Rectangle){100,(float)y,w-200,88},g->cursor==i?CYN:(Color){35,65,95,255});DrawText(origins[i],120,y+12,19,g->cursor==i?CYN:WHT);DrawText(desc[i],120,y+45,14,MUT);}}
 else if(g->screen==LOADOUT){header("STARTING LOADOUT // CHOOSE YOUR GEAR");const char *labels[]={"PERSONAL COMPUTER","CYBERSPACE","IMPLANT"};const char **sets[]={pcs[g->origin],cybers[g->origin],implants[g->origin]};int vals[]={g->pc,g->cyber,g->implant};for(int i=0;i<3;i++){int y=165+i*135;Panel((Rectangle){100,(float)y,w-200,105},g->cursor==i?CYN:(Color){35,65,95,255});DrawText(labels[i],120,y+12,13,MUT);DrawText(sets[i][vals[i]],120,y+39,22,WHT);DrawText("< LEFT / RIGHT >",w-280,y+43,13,CYN);}}
 else if(g->screen==DESKTOP){header("PERSONAL COMPUTER // SESSION ACTIVE");DrawText(g->windows?"NIGHTOS 11 // USER RUNNER":"NIGHTLINUX 6.8 // USER RUNNER",70,110,16,CYN);Panel((Rectangle){65,145,w-130,h-220},BLU);DrawText("INSTALLED APPLICATIONS",90,165,14,WHT);for(int i=0;i<7;i++){int y=205+i*43;DrawRectangle(88,y-5,w-176,34,g->cursor==i?(Color){15,38,66,255}:(Color){7,13,24,255});DrawText(apps[i],105,y,16,g->cursor==i?CYN:WHT);}DrawText(g->status,70,h-55,12,MUT);DrawText("ENTER OPEN // ESC MAIN MENU",70,h-33,12,MUT);}
 else {header("LIVE FEED // SURVEILLANCE NETWORK");Panel((Rectangle){60,120,w-120,h-190},BLU);DrawText("CAM-07 // DISTRICT 04 // SIGNAL ENCRYPTED",90,145,15,CYN);DrawText("[ CAMERA FEED PLACEHOLDER ]",w/2-170,h/2,22,MUT);DrawText("CCTV / DRONES / POLICE CAMERAS / NETWORK NODES",90,h-110,14,WHT);}
 Scanlines();
}
