#include <SDL.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/vt.h>

#define SW 1024
#define SH 640
#define C_BG       0x101D32
#define C_PANEL    0x172944
#define C_PANEL2   0x203958
#define C_CARD     0x1B304C
#define C_BLUE     0x4D91E8
#define C_CYAN     0x69C8E8
#define C_TEXT     0xE8F1FA
#define C_MUTED    0x91A9C3
#define C_LINE     0x304866

static SDL_Window *window;
static SDL_Renderer *renderer;
static int running = 1, menu_open = 0, active_window = 0;
static int mouse_x, mouse_y;
static int card_x[3], card_y;

static void color(unsigned c) {
    SDL_SetRenderDrawColor(renderer, (c>>16)&255, (c>>8)&255, c&255, 255);
}
static void rect(int x,int y,int w,int h,unsigned c) {
    SDL_Rect r={x,y,w,h}; color(c); SDL_RenderFillRect(renderer,&r);
}
static void outline(int x,int y,int w,int h,unsigned c) {
    SDL_Rect r={x,y,w,h}; color(c); SDL_RenderDrawRect(renderer,&r);
}
static void line(int x1,int y1,int x2,int y2,unsigned c) {
    color(c); SDL_RenderDrawLine(renderer,x1,y1,x2,y2);
}

/* Compact 5x7 pixel font. Kept embedded so the base image needs no font package. */
static const unsigned char glyph[37][7] = {
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
 {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
 {6,8,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
 {14,17,17,15,1,2,12},{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
 {14,17,16,16,16,17,14},{28,18,17,17,17,18,28},{31,16,16,30,16,16,31},
 {31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},
 {16,16,16,16,16,16,31},{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
 {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},
 {30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},
 {17,17,10,4,10,17,17},{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {0,0,0,0,0,0,0}
};
static void text(int x,int y,const char *s,int scale,unsigned c) {
    color(c);
    for(int i=0;s[i];i++) {
        unsigned char ch=(unsigned char)s[i];
        if(ch>='a'&&ch<='z') ch-=32;
        int n=ch>='0'&&ch<='9'?ch-'0':ch>='A'&&ch<='Z'?ch-'A'+10:36;
        for(int yy=0;yy<7;yy++) for(int xx=0;xx<5;xx++)
            if(glyph[n][yy]&(1<<(4-xx))) {
                SDL_Rect p={x+(i*6+xx)*scale,y+yy*scale,scale,scale};
                SDL_RenderFillRect(renderer,&p);
            }
    }
}
static int inside(int x,int y,int w,int h) {
    return mouse_x>=x&&mouse_x<x+w&&mouse_y>=y&&mouse_y<y+h;
}
static void switch_terminal(void) {
    int fd=open("/dev/tty0",O_RDWR|O_CLOEXEC);
    if(fd>=0){ ioctl(fd,VT_ACTIVATE,2); ioctl(fd,VT_WAITACTIVE,2); close(fd); }
}
static void icon(int x,int y,int kind) {
    rect(x,y,42,42,C_PANEL2);
    if(kind==0) { rect(x+10,y+10,22,22,C_CYAN); rect(x+15,y+15,12,12,C_PANEL2); }
    else if(kind==1) { rect(x+8,y+12,26,20,C_BLUE); rect(x+11,y+8,11,6,C_CYAN); }
    else { rect(x+11,y+8,20,26,C_CYAN); rect(x+15,y+13,12,2,C_PANEL2); rect(x+15,y+19,12,2,C_PANEL2); }
}
static void card(int x,int y,int kind,const char *name,const char *desc) {
    rect(x,y,270,112,C_CARD); outline(x,y,270,112,C_LINE);
    icon(x+16,y+18,kind);
    text(x+72,y+23,name,2,C_TEXT);
    text(x+72,y+52,desc,1,C_MUTED);
}
static void draw_files(void) {
    rect(255,118,510,390,C_PANEL); outline(255,118,510,390,C_LINE);
    rect(255,118,510,38,C_PANEL2);
    text(273,132,"HOME FILES",2,C_TEXT);
    text(725,132,"X",2,C_CYAN);
    DIR *d=opendir("/root"); struct dirent *e; int row=0;
    if(d) {
        while((e=readdir(d))&&row<12) {
            if(e->d_name[0]=='.') continue;
            int yy=170+row*25;
            rect(275,yy,18,15,e->d_type==DT_DIR?C_CYAN:C_BLUE);
            text(306,yy+3,e->d_name,1,C_TEXT);
            row++;
        }
        closedir(d);
    }
    if(!row) text(278,184,"THIS FOLDER IS EMPTY",1,C_MUTED);
    text(275,470,"READ ONLY FILE VIEW",1,C_MUTED);
}
static void draw_about(void) {
    rect(300,170,424,270,C_PANEL); outline(300,170,424,270,C_LINE);
    rect(300,170,424,38,C_PANEL2); text(318,184,"ABOUT GARRYS OS",2,C_TEXT);
    text(672,184,"X",2,C_CYAN);
    text(330,238,"GARRYS OS",4,C_CYAN);
    text(330,292,"A SMALL LINUX DESKTOP",2,C_TEXT);
    text(330,326,"BUILDROOT 2025  /  LINUX 6.12",1,C_MUTED);
    text(330,358,"RETRO PIXEL INTERFACE",1,C_MUTED);
    text(330,402,"F2  -  OPEN TERMINAL",1,C_CYAN);
}
static void draw(void) {
    int w,h; SDL_GetRendererOutputSize(renderer,&w,&h);
    rect(0,0,w,h,C_BG);
    /* quiet geometric background */
    for(int x=0;x<w;x+=48) line(x,0,x,h,0x14243A);
    for(int y=0;y<h;y+=48) line(0,y,w,y,0x14243A);

    rect(0,0,w,54,C_PANEL);
    rect(18,13,28,28,C_BLUE); rect(24,19,16,16,C_PANEL);
    text(58,18,"GARRYS OS",2,C_TEXT);
    text(220,21,"DESKTOP",1,C_MUTED);
    time_t now=time(NULL); struct tm *tm=localtime(&now); char clockbuf[32]="--:--";
    if(tm) strftime(clockbuf,sizeof clockbuf,"%H:%M",tm);
    text(w-92,21,clockbuf,2,C_CYAN);

    text(42,92,"WELCOME BACK",2,C_TEXT);
    text(42,119,"YOUR DESKTOP, READY.",1,C_MUTED);
    card(42,165,0,"FILES","BROWSE HOME FOLDER");
    card(338,165,1,"TERMINAL","CTRL ALT F2 TO OPEN");
    card(634,165,2,"ABOUT","SYSTEM INFORMATION");

    rect(0,h-48,w,48,C_PANEL);
    rect(18,h-39,110,30,menu_open?C_BLUE:C_PANEL2);
    text(35,h-30,"G MENU",2,C_TEXT);
    text(150,h-29,"GARRYS OS  /  PIXEL DESKTOP",1,C_MUTED);
    text(w-208,h-29,"ESC  CLOSE WINDOW",1,C_MUTED);

    if(menu_open) {
        rect(18,h-270,250,214,C_PANEL); outline(18,h-270,250,214,C_LINE);
        text(36,h-246,"APPLICATIONS",1,C_CYAN);
        rect(30,h-220,226,42,C_PANEL2); text(48,h-205,"FILES",2,C_TEXT);
        rect(30,h-170,226,42,C_PANEL2); text(48,h-155,"TERMINAL",2,C_TEXT);
        rect(30,h-120,226,42,C_PANEL2); text(48,h-105,"ABOUT",2,C_TEXT);
    }
    if(active_window==1) draw_files();
    if(active_window==2) draw_about();
    SDL_RenderPresent(renderer);
}
static void click(int x,int y,int w,int h) {
    if(menu_open) {
        menu_open=0;
        if(inside(30,h-220,226,42)) active_window=1;
        else if(inside(30,h-170,226,42)) switch_terminal();
        else if(inside(30,h-120,226,42)) active_window=2;
        return;
    }
    if(inside(18,h-39,110,30)){menu_open=1;return;}
    if(active_window) {
        int top=active_window==1?118:170;
        int left=active_window==1?255:300;
        int width=active_window==1?510:424;
        if(inside(left+width-45,top,45,38)) active_window=0;
        else if(!inside(left,top,width,active_window==1?390:270)) active_window=0;
        return;
    }
    if(inside(42,165,270,112)) active_window=1;
    else if(inside(338,165,270,112)) switch_terminal();
    else if(inside(634,165,270,112)) active_window=2;
}
int main(void) {
    /* The minimal Buildroot image has no X11/Wayland server.
       The session wrapper selects SDL's Linux framebuffer backend. */
    if(SDL_Init(SDL_INIT_VIDEO|SDL_INIT_EVENTS)!=0) {
        fprintf(stderr, "Garry's OS desktop: SDL video init failed: %s\\n", SDL_GetError());
        fflush(stderr);
        return 1;
    }
    window=SDL_CreateWindow("Garry's OS",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
        SW,SH,SDL_WINDOW_FULLSCREEN);
    if(!window) {
        fprintf(stderr, "Garry's OS desktop: cannot open framebuffer window: %s\\n", SDL_GetError());
        fflush(stderr);
        SDL_Quit();
        return 2;
    }
    renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED|SDL_RENDERER_PRESENTVSYNC);
    if(!renderer) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer) {
        fprintf(stderr, "Garry's OS desktop: renderer creation failed: %s\\n", SDL_GetError());
        fflush(stderr);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 3;
    }
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    while(running) {
        SDL_Event e;
        while(SDL_PollEvent(&e)) {
            if(e.type==SDL_QUIT) running=0;
            else if(e.type==SDL_KEYDOWN) {
                SDL_Keycode k=e.key.keysym.sym;
                if(k==SDLK_ESCAPE) { if(menu_open) menu_open=0; else active_window=0; }
                else if(k==SDLK_F2) switch_terminal();
                else if(k==SDLK_F1) active_window=2;
            } else if(e.type==SDL_MOUSEMOTION) {mouse_x=e.motion.x;mouse_y=e.motion.y;}
            else if(e.type==SDL_MOUSEBUTTONDOWN&&e.button.button==SDL_BUTTON_LEFT) {
                mouse_x=e.button.x;mouse_y=e.button.y;
                int w,h;SDL_GetRendererOutputSize(renderer,&w,&h);click(mouse_x,mouse_y,w,h);
            }
        }
        draw();
        SDL_Delay(16);
    }
    SDL_DestroyRenderer(renderer);SDL_DestroyWindow(window);SDL_Quit();
    return 0;
}
