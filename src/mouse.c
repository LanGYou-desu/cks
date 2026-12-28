#include "mouse.h"
#include <dos.h>
#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include "SVGA.h"

#define H 15
#define W 12

static int mouse_visible = 0;
static int mouse_drawn_x = 0;
static int mouse_drawn_y = 0;

int mouse_shape[H][W] =
{
    {1,1,0,0,0,0,0,0,0,0,0,0},
    {1,2,1,0,0,0,0,0,0,0,0,0},
    {1,2,2,1,0,0,0,0,0,0,0,0},
    {1,2,2,2,1,0,0,0,0,0,0,0},
    {1,2,2,2,2,1,0,0,0,0,0,0},
    {1,2,2,2,2,2,1,0,0,0,0,0},
    {1,2,2,2,2,2,2,1,0,0,0,0},
    {1,2,2,2,2,2,2,2,1,0,0,0},
    {1,2,2,2,2,2,2,2,2,1,0,0},
    {1,2,2,2,2,2,2,2,2,2,1,0},
    {1,2,2,2,2,2,2,1,1,1,1,1},
    {1,2,2,1,2,2,2,1,0,0,0,0},
    {1,2,1,0,1,2,2,2,1,0,0,0},
    {1,1,0,0,0,1,2,2,2,1,0,0},
    {1,0,0,0,0,0,1,1,1,1,0,0}
};

unsigned int mouse_bk[20][20];
MOUSE mouse = {0, 0, 0};

void mouse_init(void)
{
    MouseInit();
    MouseRange(0, 0, 1011, 752);
    MouseGet(&mouse);
    MouseSpeed(6, 4);
    mouse_visible = 0;
    mouse_on(mouse);
}

void MouseInit(void)
{
    union REGS regs;
    regs.x.ax = 0;
    int86(0x33, &regs, &regs);
    if (regs.x.ax == 0)
    {
        printf("mouse error");
        delay(2000);
        exit(1);
    }
}

void MouseSpeed(int x, int y)
{
    union REGS regs;
    regs.x.ax = 0x0f;
    regs.x.cx = x;
    regs.x.dx = y;
    int86(0x33, &regs, &regs);
}

void SetMouseSen(int x, int y)
{
    union REGS regs;
    regs.x.ax = 0x1a;
    regs.x.bx = x;
    regs.x.cx = y;
    int86(51, &regs, &regs);
}

unsigned int Getpixel64k(int x, int y)
{
    unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
    unsigned char page;
    unsigned long int page_dev;
    if (x < 0 || x >= SCR_WIDTH || y < 0 || y >= SCR_HEIGHT)
    {
        return 0;
    }
    page_dev = ((unsigned long int)y << 10) + (unsigned long int)x;
    page = (unsigned char)(page_dev >> 15);
    Selectpage(page);
    return video_buffer[(unsigned int)(page_dev & 0x7FFFUL)];
}

void MouseRange(int x1, int y1, int x2, int y2)
{
    union REGS m;
    m.x.ax = 7;
    m.x.cx = x1;
    m.x.dx = x2;
    int86(0x33, &m, &m);
    m.x.ax = 8;
    m.x.cx = y1;
    m.x.dx = y2;
    int86(0x33, &m, &m);
}

int MouseBut(MOUSE *m)
{
    union REGS regs;
    regs.x.ax = 3;
    int86(0x33, &regs, &regs);
    m->key = regs.x.bx;
    return m->key;
}

int MouseGet(MOUSE *m)
{
    union REGS regs;
    regs.x.ax = 3;
    int86(0x33, &regs, &regs);
    m->x = regs.x.cx;
    m->y = regs.x.dx;
    m->key = regs.x.bx;
    return m->key;
}

void MouseSet(int x, int y)
{
    union REGS regs;
    mouse_off(&mouse);
    regs.x.ax = 4;
    regs.x.cx = x;
    regs.x.dx = y;
    int86(0x33, &regs, &regs);
    mouse.x = x;
    mouse.y = y;
    mouse_on(mouse);
}

int MouseIn(int x1, int y1, int x2, int y2)
{
    return (mouse.x >= x1 && mouse.x <= x2 && mouse.y >= y1 && mouse.y <= y2);
}

int mouse_press(int x1, int y1, int x2, int y2)
{
    MOUSE m = {0, 0, 0};
    MouseGet(&m);
    if (m.x >= x1 && m.x <= x2 && m.y >= y1 && m.y <= y2 && ((m.key & 1) == 1))
    {
        return 1;
    }
    else if (m.x >= x1 && m.x <= x2 && m.y >= y1 && m.y <= y2)
    {
        return 2;
    }
    return 0;
}

void mouse_wait_release(void)
{
    MOUSE m;
    int guard = 0;
    while (guard < 400)
    {
        MouseGet(&m);
        if ((m.key & 1) == 0) break;
        mouse_show(&mouse);
        delay(5);
        guard++;
    }
}

int mouse_click(int x1, int y1, int x2, int y2)
{
    if (mouse_press(x1, y1, x2, y2) == 1)
    {
        mouse_wait_release();
        return 1;
    }
    return 0;
}

void mouse_on(MOUSE m)
{
    int i, j, py, px;
    unsigned int far * const vram = (unsigned int far *)0xa0000000L;
    unsigned int far *row;
    if (mouse_visible) return;
    MouseGet(&mouse);
    m = mouse;
    mouse_drawn_x = m.x;
    mouse_drawn_y = m.y;
    for (i = 0; i < H; i++)
    {
        py = m.y + i;
        if (py < 0 || py >= SCR_HEIGHT) continue;
        SVGA_SET_PAGE((unsigned char)(py >> 5));
        row = vram + (unsigned int)((py & 31) << 10) + m.x;
        for (j = 0; j < W; j++)
        {
            if (mouse_shape[i][j] == 0) continue;
            px = m.x + j;
            if (px < 0 || px >= SCR_WIDTH) continue;
            mouse_bk[i][j] = row[j];
            row[j] = (mouse_shape[i][j] == 1) ? 0x0000 : 0xFFFF;
        }
    }
    mouse_visible = 1;
}

void mouse_off(MOUSE *m)
{
    int i, j, py, px;
    unsigned int far * const vram = (unsigned int far *)0xa0000000L;
    unsigned int far *row;
    (void)m;
    if (!mouse_visible) return;
    for (i = 0; i < H; i++)
    {
        py = mouse_drawn_y + i;
        if (py < 0 || py >= SCR_HEIGHT) continue;
        SVGA_SET_PAGE((unsigned char)(py >> 5));
        row = vram + (unsigned int)((py & 31) << 10) + mouse_drawn_x;
        for (j = 0; j < W; j++)
        {
            if (mouse_shape[i][j] == 0) continue;
            px = mouse_drawn_x + j;
            if (px < 0 || px >= SCR_WIDTH) continue;
            row[j] = mouse_bk[i][j];
        }
    }
    mouse_visible = 0;
}

void mouse_show(MOUSE *m)
{
    int x, y;
    x = m->x;
    y = m->y;
    MouseGet(m);
    if (!mouse_visible)
    {
        mouse_on(*m);
        return;
    }
    if (m->x != x || m->y != y || m->x != mouse_drawn_x || m->y != mouse_drawn_y)
    {
        mouse_off(m);
        mouse_on(*m);
    }
}

void Curinit(void)
{
    _AX = 0;
    geninterrupt(0x33);
    _AX = 7; _CX = 10; _DX = 1000;
    geninterrupt(0x33);
    _AX = 8; _CX = 10; _DX = 750;
    geninterrupt(0x33);
}

void draw_mouse(int mx, int my)
{
    int i, j;
    for (i = 0; i < H; i++)
    {
        for (j = 0; j < W; j++)
        {
            if (mouse_shape[i][j] == 1)
                Putpixel64k(mx + j, my + i, 0);
            else if (mouse_shape[i][j] == 2)
                Putpixel64k(mx + j, my + i, 0xFFFF);
        }
    }
}

void CurShow(void) { Cursor(500, 500, 2); }
void Curhide(void) { Cursor(500, 500, 1); }

void Cursor(int x, int y, int flag)
{
    static unsigned int far *tempgraph = NULL;
    static int mx = 500, my = 500;
    if (tempgraph == NULL)
    {
        tempgraph = (unsigned int far *)malloc(1000);
    }
    if (1 <= x && x <= 1000 && 1 <= y && y <= 750)
    {
        switch (flag)
        {
            case 1:
                Put_image(mx, my, mx + 16, my + 15, tempgraph);
                break;
            case 2:
                _AX = 3;
                geninterrupt(0x33);
                mx = _CX;
                my = _DX;
                Get_image(mx, my, mx + 16, my + 15, tempgraph);
                draw_mouse(mx, my);
                break;
        }
    }
}

void getmouse(int *button, int *x, int *y)
{
    static int mx, my, mbutton;
    _AX = 3;
    geninterrupt(0x33);
    mbutton = _BL;
    mx = _CX;
    my = _DX;
    if (button != NULL) *button = mbutton;
    if (x != NULL && y != NULL) { *x = mx; *y = my; }
}
