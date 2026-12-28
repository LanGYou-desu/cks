#include "allfunc.h"

void draw_trace(int robonum)
{
    int i, j;
    int x = 0, y = 0, px = 0, py = 0, type = 0;
    FILE *fp;
    unsigned int cols[3];
    char tracefile[3][30] = {
        "path\\robot1.log",
        "path\\robot2.log",
        "path\\robot3.log"
    };
    int any_drawn = 0;

    cols[0] = COL_DANGER;
    cols[1] = COL_CYAN;
    cols[2] = COL_SUCCESS;

    if (robonum > 3) robonum = 3;
    for (i = 0; i < robonum; i++)
    {
        j = 0;
        fp = fopen(tracefile[i], "r");
        if (fp == NULL) continue;
        any_drawn = 1;
        while (fscanf(fp, "%d,%d,%d", &x, &y, &type) == 3)
        {
            if (j == 0)
            {
                px = x; py = y; j = 1;
            }
            else
            {
                if (abs(x - px) < 80 && abs(y - py) < 80)
                {
                    Line_Thick(px, py, x, y, 2, cols[i]);
                }
                px = x; py = y;
            }
        }
        fclose(fp);
    }
    if (!any_drawn)
    {
        draw_toast(220, 4, 804, 38, "暂无轨迹日志，请先运行一次模拟！", 3);
    }
    else
    {
        draw_toast(220, 4, 804, 38, "已绘制全部 AGV 历史运动轨迹", 1);
    }
}

static void replay_auto(int robonum, int speed, int *item, int is_out)
{
    int i, active;
    int x[3] = {0,0,0}, y[3] = {0,0,0}, type[3] = {0,0,0};
    int px[3] = {0,0,0}, py[3] = {0,0,0}, ptype[3] = {0,0,0};
    int has_prev[3] = {0,0,0};
    SHHEAD *shhp = NULL;
    FILE *fp[3] = {NULL, NULL, NULL};
    char mockfile[3][30] = {
        "path\\robot1.log",
        "path\\robot2.log",
        "path\\robot3.log"
    };

    if (robonum < 1) return;
    if (robonum > 3) robonum = 3;

    shhp = init_shelflist();
    shhp = create_shelflist(shhp, item);
    if (is_out) init_item(item, shhp);

    for (i = 0; i < robonum; i++)
    {
        fp[i] = fopen(mockfile[i], "r");
    }

    if (fp[0] == NULL)
    {
        draw_toast(220, 4, 804, 38, "暂无回放日志，请先运行一次模拟！", 3);
        delay(800);
        for (i = 0; i < robonum; i++) if (fp[i] != NULL) fclose(fp[i]);
        free_shelf(shhp);
        return;
    }

    draw_toast(220, 4, 804, 38, "回放重演中... 按 ESC 可随时中止", 0);

    while (1)
    {
        if (kbhit() && getch() == 0x1B) break;

        active = 0;
        for (i = 0; i < robonum; i++)
        {
            if (fp[i] != NULL && fscanf(fp[i], "%d,%d,%d", &x[i], &y[i], &type[i]) == 3)
            {
                active = 1;
                if (!is_out && type[i] == 0 && ptype[i] != 0)
                {
                    item_in(shhp, ptype[i]);
                    update_shelf(ptype[i], shhp);
                }
                else if (is_out && type[i] != 0 && ptype[i] == 0)
                {
                    item_out(shhp, type[i]);
                    update_shelf(type[i], shhp);
                }
                ptype[i] = type[i];
            }
        }
        if (!active) break;

        /* 先无痕恢复旧区域，再统一绘制全部机器人（修复了原3号机遗漏px3/py3的严重残影Bug） */
        for (i = 0; i < robonum; i++)
        {
            if (has_prev[i])
            {
                restore_map_rect(px[i] - 27, py[i] - 27, px[i] + 27, py[i] + 27, 0, 1);
            }
            else
            {
                restore_map_rect(point[9 + i].x - 27, point[9 + i].y - 27,
                                 point[9 + i].x + 27, point[9 + i].y + 27, 0, 1);
            }
        }
        for (i = 0; i < robonum; i++)
        {
            if (x[i] > 0 && y[i] > 0)
            {
                draw_robot_ex(x[i], y[i], type[i], i + 1, 100, 0);
                px[i] = x[i];
                py[i] = y[i];
                has_prev[i] = 1;
            }
        }
        delay(speed);
    }

    for (i = 0; i < robonum; i++)
    {
        if (fp[i] != NULL) fclose(fp[i]);
    }
    free_shelf(shhp);
}

void watchMockin(int robonum, int speed, int *item)
{
    replay_auto(robonum, speed, item, 0);
}

void watchMockout(int robonum, int speed, int *item)
{
    replay_auto(robonum, speed, item, 1);
}

void quick_charge(ROHEAD *rohp)
{
    RONODE *p;
    if (rohp == NULL) return;
    p = rohp->head;
    while (p != NULL)
    {
        p->robot.energy = 100.0f;
        p = p->next;
    }
}

void rehand(int flag, int *item)
{
    int x = 0, y = 0, px = 308, py = 710;
    int type = 0, ptype = 0, first = 1;
    SHHEAD *shhp = NULL;
    FILE *fp = NULL;

    shhp = init_shelflist();
    shhp = create_shelflist(shhp, item);

    mouse_off(&mouse);
    draw_mock_hand();
    if (flag == 2) init_item(item, shhp);

    fp = fopen((flag == 1) ? "path\\pathin.log" : "path\\pathout.log", "r");
    if (fp == NULL)
    {
        draw_toast(220, 4, 804, 38, "暂无手动操控回放记录！", 3);
        delay(800);
        free_shelf(shhp);
        mouse_on(mouse);
        return;
    }

    draw_toast(220, 4, 804, 38, "手动路径回放中... 按 ESC 退出", 0);

    while (fscanf(fp, "%d %d %d", &x, &y, &type) == 3)
    {
        if (kbhit() && getch() == 0x1B) break;

        if (flag == 1 && type == 0 && ptype != 0)
        {
            item_in(shhp, ptype);
            update_shelf(ptype, shhp);
        }
        else if (flag == 2 && type != 0 && ptype == 0)
        {
            item_out(shhp, type);
            update_shelf(type, shhp);
        }
        ptype = type;

        if (first)
        {
            restore_map_rect(308 - 27, 710 - 27, 308 + 27, 710 + 27, 0, 0);
            first = 0;
        }
        else
        {
            restore_map_rect(px - 27, py - 27, px + 27, py + 27, 0, 0);
        }
        draw_robot_ex(x, y, type, 1, 100, 0);
        px = x;
        py = y;
        delay(18);
    }

    fclose(fp);
    free_shelf(shhp);
    draw_toast(220, 4, 804, 38, "手动路径回放结束！", 1);
    delay(600);
    mouse_on(mouse);
}
