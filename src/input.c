#include "allfunc.h"

void input(int x1, int y1, char *name, int num, int a1, int b1, int c1, int d1)
{
    int i = 0, k, key, ch;
    int border = x1 + 8;
    int cy = y1 + 10;
    int max_chars = num;

    if (max_chars > 18) max_chars = 18;

    i = (int)strlen(name);
    for (k = 0; k < i; k++)
    {
        Put_Asc16_Size(border + k * 16, cy, 2, 2, name[k], COL_TEXT_DARK);
    }
    border += 16 * i;

    while (bioskey(1)) bioskey(0);
    mouse_wait_release();

    while (1)
    {
        show_gb(border, cy + 2);
        for (k = 0; k < 45; k++)
        {
            delay(4);
            if (bioskey(1) || MouseGet(&mouse))
            {
                if (bioskey(1) || (mouse.key & 1)) break;
            }
        }

        if (bioskey(1))
        {
            key = bioskey(0);
            ch = key & 0x00FF;
            if (ch == '\r' || ch == '\n' || ch == 0x1B || ch == '\t')
            {
                break;
            }
            else if (ch == '\b' && i > 0)
            {
                bar1(border, cy - 2, border + 4, cy + 30, COL_WHITE);
                border -= 16;
                i--;
                name[i] = '\0';
                bar1(border, cy - 2, border + 18, cy + 30, COL_WHITE);
            }
            else if (i < max_chars &&
                     (('0' <= ch && ch <= '9') ||
                      ('a' <= ch && ch <= 'z') ||
                      ('A' <= ch && ch <= 'Z') ||
                      ch == '_'))
            {
                if ('A' <= ch && ch <= 'Z') ch += 32;
                bar1(border, cy - 2, border + 18, cy + 30, COL_WHITE);
                name[i] = (char)ch;
                i++;
                name[i] = '\0';
                Put_Asc16_Size(border, cy, 2, 2, (char)ch, COL_TEXT_DARK);
                border += 16;
            }
        }

        if ((MouseGet(&mouse) & 1) && !MouseIn(a1, b1, c1, d1))
        {
            break;
        }

        bar1(border, cy - 2, border + 4, cy + 30, COL_WHITE);
        for (k = 0; k < 45; k++)
        {
            delay(4);
            if (bioskey(1) || (MouseGet(&mouse) & 1)) break;
        }
    }
    bar1(border, cy - 2, border + 4, cy + 30, COL_WHITE);
}
