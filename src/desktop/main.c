#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void fill(SDL_Renderer *r, int x, int y, int w, int h, int rr, int gg, int bb) {
    SDL_Rect q = {x,y,w,h}; SDL_SetRenderDrawColor(r,rr,gg,bb,255); SDL_RenderFillRect(r,&q);
}
static void text(SDL_Renderer *r, int x, int y, const char *s, int scale, int rr, int gg, int bb) {
    /* Tiny built-in 5x7 bitmap font for a deliberately retro, dependency-free UI. */
    static const unsigned char glyph[37][7] = {
      {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14}, {14,17,1,2,4,8,31},
      {30,1,1,14,1,1,30}, {2,6,10,18,31,2,2}, {31,16,16,30,1,1,30},
      {6,8,16,30,17,17,14}, {31,1,2,4,8,8,8}, {14,17,17,14,17,17,14},
      {14,17,17,15,1,2,12}, {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30},
      {14,17,16,16,16,17,14}, {28,18,17,17,17,18,28},
      {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
      {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17},
      {14,4,4,4,4,4,14}, {7,2,2,2,18,18,12},
      {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
      {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17},
      {14,17,17,17,17,17,14}, {30,17,17,30,16,16,16},
      {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
      {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4},
      {17,17,17,17,17,17,14}, {17,17,17,17,17,10,4},
      {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
      {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31},
      {0,0,0,0,0,0,0}
    };
    SDL_SetRenderDrawColor(r,rr,gg,bb,255);
    for (int i=0;s[i];i++) {
        char c=s[i]; if(c>='a'&&c<='z') c-=32;
        int idx = c>='A'&&c<='Z' ? c-'A'+10 : c>='0'&&c<='9' ? c-'0' : 36;
        for(int yy=0;yy<7;yy++) for(int xx=0;xx<5;xx++)
            if(glyph[idx][yy] & (1<<(4-xx))) {
                SDL_Rect p={x+(i*6+xx)*scale,y+yy*scale,scale,scale}; SDL_RenderFillRect(r,&p);
            }
    }
}
int main(void) {
    if (SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)!=0) return 1;
    SDL_DisplayMode dm; SDL_GetCurrentDisplayMode(0,&dm);
    int w=dm.w>0?dm.w:1024, h=dm.h>0?dm.h:768;
    SDL_Window *win=SDL_CreateWindow("Garry's OS",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,w,h,SDL_WINDOW_FULLSCREEN_DESKTOP);
    if(!win) win=SDL_CreateWindow("Garry's OS",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,1024,768,0);
    SDL_Renderer *r=SDL_CreateRenderer(win,-1,SDL_RENDERER_ACCELERATED);
    if(!r) r=SDL_CreateRenderer(win,-1,SDL_RENDERER_SOFTWARE);
    if(!r) return 2;
    int running=1, scale=(w<900?2:3);
    while(running) {
        SDL_Event e;
        while(SDL_PollEvent(&e)) {
            if(e.type==SDL_QUIT) running=0;
            if(e.type==SDL_KEYDOWN && e.key.keysym.sym==SDLK_ESCAPE) running=0;
            if(e.type==SDL_MOUSEBUTTONDOWN) {
                int mx=e.button.x,my=e.button.y;
                if(mx<220 && my>105 && my<190) system("xterm >/dev/null 2>&1 &");
                if(mx<220 && my>205 && my<290) system("xterm -e garry-install >/dev/null 2>&1 &");
            }
        }
        fill(r,0,0,w,h,34,48,62);
        fill(r,0,0,w,34,35,44,55);
        text(r,18,12,"GARRYS OS",2,235,235,225);
        text(r,w-190,12,"DESKTOP 1.0",2,205,205,195);
        fill(r,0,h-30,w,30,28,35,44);
        text(r,14,h-22,"MENU",2,235,235,225);
        fill(r,24,62,220,150,44,61,73);
        fill(r,24,62,220,30,177,76,45);
        text(r,38,72,"GARRY DESKTOP",1,255,255,245);
        text(r,44,120,"TERMINAL",2,240,240,225);
        text(r,44,220,"INSTALL",2,240,240,225);
        text(r,270,h-22,"ESC TO EXIT",1,180,190,195);
        SDL_RenderPresent(r);
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(r); SDL_DestroyWindow(win); SDL_Quit(); return 0;
}
