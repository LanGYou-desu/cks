#ifndef MOUSE_H
#define MOUSE_H

typedef struct mouse
{
    int x;
    int y;
    int key;
} MOUSE;

void mouse_init(void);
void MouseInit(void);
void MouseRange(int x1, int y1, int x2, int y2);
int MouseBut(MOUSE *mouse);
int MouseGet(MOUSE *mouse);
void MouseSpeed(int x, int y);
void SetMouseSen(int x, int y);
void mouse_off(MOUSE *mouse);
void MouseSet(int x, int y);
void mouse_on(MOUSE mouse);
void mouse_show(MOUSE *mouse);
int MouseIn(int x1, int y1, int x2, int y2);
int mouse_press(int x1, int y1, int x2, int y2);
int mouse_click(int x1, int y1, int x2, int y2);
void mouse_wait_release(void);
unsigned int Getpixel64k(int x, int y);
void draw_mouse(int mx, int my);
void CurShow(void);
void Cursor(int x, int y, int flag);
void Curinit(void);
void Curhide(void);
void getmouse(int *button, int *x, int *y);

#endif
