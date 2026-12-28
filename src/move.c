#include "allfunc.h"

void movef(ROBO *p)
{
    restore_map_rect(p->x - 27, p->y - 27, p->x + 27, p->y + 27, 0, 0);
    p->y -= FL;
    draw_robot_ex(p->x, p->y, p->flag, 1, (int)p->energy, 0);
    delay(SD);
}

void moveb(ROBO *p)
{
    restore_map_rect(p->x - 27, p->y - 27, p->x + 27, p->y + 27, 0, 0);
    p->y += FL;
    draw_robot_ex(p->x, p->y, p->flag, 1, (int)p->energy, 0);
    delay(SD);
}

void movel(ROBO *p)
{
    restore_map_rect(p->x - 27, p->y - 27, p->x + 27, p->y + 27, 0, 0);
    p->x -= FL;
    draw_robot_ex(p->x, p->y, p->flag, 1, (int)p->energy, 0);
    delay(SD);
}

void mover(ROBO *p)
{
    restore_map_rect(p->x - 27, p->y - 27, p->x + 27, p->y + 27, 0, 0);
    p->x += FL;
    draw_robot_ex(p->x, p->y, p->flag, 1, (int)p->energy, 0);
    delay(SD);
}
