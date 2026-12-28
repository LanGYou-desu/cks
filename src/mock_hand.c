#include "allfunc.h"

static void draw_hand_hud(int battery, int cargo, int *rem, int is_out, int turbo)
{
    char buf[36];
    unsigned int bcol = (battery < 30) ? COL_DANGER : (battery < 60 ? COL_PRIMARY : COL_SUCCESS);
    char *cname[4];
    cname[0] = "空载"; cname[1] = "一类货"; cname[2] = "二类货"; cname[3] = "三类货";

    bar1(924, 0, 1023, 767, COL_WHITE);
    Line1(924, 0, 924, 767, COL_BORDER);
    Line1(925, 0, 925, 767, COL_BORDER);
    prt_hz16_asc16_size(942, 14, 1, 1, is_out ? "手动出库" : "手动入库", COL_TEXT_DARK, "HZK\\HZK16");
    Line1(932, 36, 1016, 36, COL_BORDER_SOFT);

    bar1(930, 44, 1018, 128, COL_BG_LIGHT); bar2(930, 44, 1018, 128, COL_BORDER);
    prt_hz16_asc16_size(942, 54, 1, 1, "剩余电量", COL_TEXT_SUB, "HZK\\HZK16");
    sprintf(buf, "%d%%", battery);
    put_asc16_size(944, 78, 2, 2, buf, COL_TEXT_DARK);
    draw_progress_bar(936, 108, 76, 12, battery, bcol);

    bar1(930, 140, 1018, 212, COL_CYAN_SOFT); bar2(930, 140, 1018, 212, COL_BORDER);
    prt_hz16_asc16_size(942, 148, 1, 1, "当前载货", COL_TEXT_SUB, "HZK\\HZK16");
    prt_hz16_asc16_size(942, 178, 1, 1, cname[(cargo>=0&&cargo<=3)?cargo:0], COL_TEXT_DARK, "HZK\\HZK16");

    bar1(930, 224, 1018, 274, turbo ? COL_PRIMARY : COL_BG_LIGHT);
    bar2(930, 224, 1018, 274, COL_BORDER);
    sprintf(buf, "速度:%dx", turbo ? 2 : 1);
    prt_hz16_asc16_size(944, 241, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

    bar1(930, 286, 1018, 430, COL_BG_LIGHT); bar2(930, 286, 1018, 430, COL_BORDER);
    prt_hz16_asc16_size(942, 296, 1, 1, "待完任务", COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "1类: %d", rem[0]); prt_hz16_asc16_size(938, 330, 1, 1, buf, COL_CARGO1_TOP, "HZK\\HZK16");
    sprintf(buf, "2类: %d", rem[1]); prt_hz16_asc16_size(938, 362, 1, 1, buf, COL_CARGO2_TOP, "HZK\\HZK16");
    sprintf(buf, "3类: %d", rem[2]); prt_hz16_asc16_size(938, 394, 1, 1, buf, COL_CARGO3_TOP, "HZK\\HZK16");

    bar1(930, 444, 1018, 670, COL_CYAN_SOFT); bar2(930, 444, 1018, 670, COL_BORDER);
    prt_hz16_asc16_size(942, 456, 1, 1, "操作指南", COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 488, 1, 1, "WASD移动", COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 516, 1, 1, "方向键同", COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 544, 1, 1, "Space加速", COL_CYAN, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 578, 1, 1, "顶:充电", COL_SUCCESS_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 606, 1, 1, "底:装卸", COL_CYAN, "HZK\\HZK16");
    prt_hz16_asc16_size(936, 634, 1, 1, "ESC停止", COL_DANGER, "HZK\\HZK16");
}

static void draw_target_guide(int cargo, int show)
{
    unsigned int col = show ? COL_PRIMARY : COL_BG_CANVAS;
    if (cargo == 1)
    { bar2(222, 362, 260, 434, col); bar2(223, 363, 259, 433, col); }
    else if (cargo == 2)
    {
        bar2(432, 362, 468, 434, col); bar2(433, 363, 467, 433, col);
        bar2(558, 362, 594, 434, col); bar2(559, 363, 593, 433, col);
    }
    else if (cargo == 3)
    { bar2(766, 362, 804, 434, col); bar2(767, 363, 803, 433, col); }
}

static int read_dir_key(void)
{
    int ch;
    if (!kbhit()) return 0;
    ch = getch();
    if (ch == 0 || ch == 0xE0)
    {
        ch = getch();
        if (ch == 72) return 'w';
        if (ch == 80) return 's';
        if (ch == 75) return 'a';
        if (ch == 77) return 'd';
        return 0;
    }
    if (ch == 'W') return 'w';
    if (ch == 'S') return 's';
    if (ch == 'A') return 'a';
    if (ch == 'D') return 'd';
    return ch;
}

void draw_mock_hand(void)
{
    bar1(0, 0, 1023, 767, COL_BG_CANVAS);
    draw_warehouse_map(0, 0);

    bar1(0, 0, 100, 767, COL_WHITE);
    Line1(100, 0, 100, 767, COL_BORDER);
    Line1(101, 0, 101, 767, COL_BORDER);
    draw_ui_btn(8, 8, 92, 48, 3, COL_PRIMARY, COL_BORDER);
    puthz(26, 15, "返回", 24, 24, COL_TEXT_DARK);

    draw_ui_btn(8, 66, 92, 118, 3, COL_SUCCESS_BG, COL_BORDER);
    prt_hz16_asc16_size(18, 83, 1, 1, "开始操控", COL_TEXT_DARK, "HZK\\HZK16");

    draw_ui_btn(8, 132, 92, 184, 3, COL_CYAN_SOFT, COL_BORDER);
    prt_hz16_asc16_size(18, 149, 1, 1, "路径回放", COL_TEXT_DARK, "HZK\\HZK16");

    draw_hand_robot(308, 710);
}

void draw_hand_robot(int x, int y) { draw_robot_ex(x, y, 0, 1, 100, 0); }

int isCollision(int rx1, int ry1, int rx2, int ry2, OBS o)
{ return (rx1 < o.x2) && (rx2 > o.x1) && (ry1 < o.y2) && (ry2 > o.y1); }

static int check_hand_dir(int x, int y, int dir)
{
    int i, rx1 = x - 25, ry1 = y - 25, rx2 = x + 25, ry2 = y + 25;
    if (dir == 1)      { ry1 -= FL; ry2 -= FL; }
    else if (dir == 2) { ry1 += FL; ry2 += FL; }
    else if (dir == 3) { rx1 -= FL; rx2 -= FL; }
    else if (dir == 4) { rx1 += FL; rx2 += FL; }
    if (rx1 < 106 || rx2 > 918 || ry1 < 6 || ry2 > 760) return 1;
    for (i = 1; i < 7; i++)
        if (isCollision(rx1, ry1, rx2, ry2, obs[i])) return 1;
    return 0;
}

int judge_obs(int x, int y)
{
    if (check_hand_dir(x, y, 1)) return 1;
    if (check_hand_dir(x, y, 2)) return 2;
    if (check_hand_dir(x, y, 3)) return 3;
    if (check_hand_dir(x, y, 4)) return 4;
    return 0;
}

static void record_hand_timestep(void)
{
    timestep = (timestep % 3) + 1;
    if (report_count < 3) report_count++;
}

int mock_handin(int *flag, int *item)
{
    int i, key, random, titem[3], done[3] = {0,0,0}, ran = 0, last_bat = -1, last_cargo = -1, turbo = 0, steps;
    SHHEAD *shhp = NULL; ROBO rob; FILE *fp = NULL;
    for (i = 0; i < 3; i++) titem[i] = item[i];

    mouse_off(&mouse);
    draw_mock_hand(); draw_hand_hud(100, 0, titem, 0, 0);
    draw_toast(210, 4, 814, 38, "按 Enter 或点击 [开始操控] 驾驶 AGV 完成入库", 0);
    mouse_on(mouse); mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        key = read_dir_key();

        if (mouse_click(8, 132, 92, 184))
        {
            rehand(1, item);
            mouse_off(&mouse); draw_mock_hand(); draw_hand_hud(100, 0, titem, 0, turbo); mouse_on(mouse);
            continue;
        }
        else if (mouse_click(8, 8, 92, 48))
        {
            if (ran && (done[0]+done[1]+done[2]) > 0)
            {
                for (i = 0; i < 3; i++) statistics_in[i] += done[i];
                record_hand_timestep(); update_report(1, done, NULL, 0, 0);
            }
            *flag = 7; return 0;
        }

        if (key == 0x0D || mouse_click(8, 66, 92, 118))
        {
            for (i = 0; i < 3; i++) { titem[i] = item[i]; done[i] = 0; }
            fp = fopen("path\\pathin.log", "w");
            shhp = init_shelflist(); shhp = create_shelflist(shhp, item);
            rob.x = 308; rob.y = 710; rob.flag = 0; rob.energy = 100.0f;

            mouse_off(&mouse);
            draw_mock_hand(); draw_robot_ex(rob.x, rob.y, 0, 1, 100, 0);
            draw_hand_hud(100, 0, titem, 0, turbo);
            last_bat = 100; last_cargo = 0; ran = 1;

            while (1)
            {
                key = read_dir_key();
                if (key == ' ') { turbo = !turbo; draw_hand_hud((int)rob.energy, rob.flag, titem, 0, turbo); }

                if ((rob.x > 370 && rob.x < 655) && (rob.y > 90 && rob.y < 190) && rob.energy < 100.0f)
                { rob.energy += 0.8f; if (rob.energy > 100.0f) rob.energy = 100.0f; }

                if ((rob.x > 370 && rob.x < 655) && (rob.y > 645 && rob.y < 751) && rob.flag == 0 && (titem[0]+titem[1]+titem[2] > 0))
                {
                    do { random = random_num(); } while (titem[random] <= 0);
                    rob.flag = random + 1;
                    draw_target_guide(rob.flag, 1);
                    draw_robot_ex(rob.x, rob.y, rob.flag, 1, (int)rob.energy, 0);
                }

                if ((int)rob.energy != last_bat || rob.flag != last_cargo)
                { last_bat = (int)rob.energy; last_cargo = rob.flag; draw_hand_hud(last_bat, last_cargo, titem, 0, turbo); }

                if (rob.energy <= 0.0f)
                {
                    if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; }
                    draw_toast(220, 340, 780, 412, "电量耗尽！请及时前往顶部充电站补能。", 2);
                    delay(1200); break;
                }
                if (key == 0x1B)
                { if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; } break; }

                steps = turbo ? 2 : 1;
                while (steps-- > 0)
                {
                    if (key == 'w' && !check_hand_dir(rob.x, rob.y, 1)) { movef(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 's' && !check_hand_dir(rob.x, rob.y, 2)) { moveb(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 'a' && !check_hand_dir(rob.x, rob.y, 3)) { movel(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 'd' && !check_hand_dir(rob.x, rob.y, 4)) { mover(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else break;
                    if (fp) fprintf(fp, "%d %d %d\n", rob.x, rob.y, rob.flag);
                }

                if (rob.flag != 0)
                {
                    int dropped = 0;
                    if ((rob.y>=348&&rob.y<=448)&&(rob.x>=219&&rob.x<=266)&&rob.flag==1) dropped = 1;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=424&&rob.x<=471)&&rob.flag==2) dropped = 2;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=555&&rob.x<=602)&&rob.flag==2) dropped = 2;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=760&&rob.x<=807)&&rob.flag==3) dropped = 3;
                    if (dropped > 0)
                    {
                        draw_target_guide(dropped, 0);
                        rob.flag = 0; titem[dropped - 1]--; done[dropped - 1]++;
                        item_in(shhp, dropped); update_shelf(dropped, shhp);
                        draw_robot_ex(rob.x, rob.y, 0, 1, (int)rob.energy, 0);
                        draw_hand_hud((int)rob.energy, 0, titem, 0, turbo);
                        if (fp) fprintf(fp, "%d %d %d\n", rob.x, rob.y, 0);
                    }
                }
                if (titem[0]==0 && titem[1]==0 && titem[2]==0)
                {
                    if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; }
                    draw_toast(240, 340, 760, 412, "全部手动入库任务完成！可点击回放查看。", 1);
                    delay(1100); break;
                }
                delay(14);
            }
            mouse_on(mouse);
        }
        delay(10);
    }
}

int mock_handout(int *flag, int *item)
{
    int i, key, rem[3], done[3] = {0,0,0}, ran = 0, last_bat = -1, last_cargo = -1, turbo = 0, steps;
    SHHEAD *shhp = NULL; ROBO rob; FILE *fp = NULL;
    for (i = 0; i < 3; i++) rem[i] = item[i];

    mouse_off(&mouse);
    draw_mock_hand(); draw_hand_hud(100, 0, rem, 1, 0);
    draw_toast(210, 4, 814, 38, "按 Enter 或点击 [开始操控] 驾驶 AGV 完成出库", 0);
    mouse_on(mouse); mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        key = read_dir_key();

        if (mouse_click(8, 132, 92, 184))
        {
            rehand(2, item);
            mouse_off(&mouse); draw_mock_hand(); draw_hand_hud(100, 0, rem, 1, turbo); mouse_on(mouse);
            continue;
        }
        else if (mouse_click(8, 8, 92, 48))
        {
            if (ran && (done[0]+done[1]+done[2]) > 0)
            {
                for (i = 0; i < 3; i++) statistics_out[i] += done[i];
                record_hand_timestep(); update_report(1, done, NULL, 1, 0);
            }
            *flag = 7; return 0;
        }

        if (key == 0x0D || mouse_click(8, 66, 92, 118))
        {
            for (i = 0; i < 3; i++) { rem[i] = item[i]; done[i] = 0; }
            fp = fopen("path\\pathout.log", "w");
            shhp = init_shelflist(); shhp = create_shelflist(shhp, item);
            rob.x = 308; rob.y = 710; rob.flag = 0; rob.energy = 100.0f;

            mouse_off(&mouse);
            draw_mock_hand(); init_item(item, shhp);
            draw_robot_ex(rob.x, rob.y, 0, 1, 100, 0);
            draw_hand_hud(100, 0, rem, 1, turbo);
            last_bat = 100; last_cargo = 0; ran = 1;

            while (1)
            {
                key = read_dir_key();
                if (key == ' ') { turbo = !turbo; draw_hand_hud((int)rob.energy, rob.flag, rem, 1, turbo); }

                if ((rob.x > 370 && rob.x < 655) && (rob.y > 90 && rob.y < 190) && rob.energy < 100.0f)
                { rob.energy += 0.8f; if (rob.energy > 100.0f) rob.energy = 100.0f; }

                if ((rob.x > 370 && rob.x < 655) && (rob.y > 645 && rob.y < 751) && rob.flag != 0)
                {
                    int c = rob.flag;
                    if (c >= 1 && c <= 3) { done[c-1]++; if (rem[c-1] > 0) rem[c-1]--; }
                    rob.flag = 0;
                    draw_robot_ex(rob.x, rob.y, 0, 1, (int)rob.energy, 0);
                    draw_hand_hud((int)rob.energy, 0, rem, 1, turbo);
                    if (fp) fprintf(fp, "%d %d %d\n", rob.x, rob.y, 0);
                }

                if ((int)rob.energy != last_bat || rob.flag != last_cargo)
                { last_bat = (int)rob.energy; last_cargo = rob.flag; draw_hand_hud(last_bat, last_cargo, rem, 1, turbo); }

                if (rob.energy <= 0.0f)
                {
                    if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; }
                    draw_toast(220, 340, 780, 412, "电量耗尽！请及时前往顶部充电站补能。", 2);
                    delay(1200); break;
                }
                if (key == 0x1B)
                { if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; } break; }

                steps = turbo ? 2 : 1;
                while (steps-- > 0)
                {
                    if (key == 'w' && !check_hand_dir(rob.x, rob.y, 1)) { movef(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 's' && !check_hand_dir(rob.x, rob.y, 2)) { moveb(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 'a' && !check_hand_dir(rob.x, rob.y, 3)) { movel(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else if (key == 'd' && !check_hand_dir(rob.x, rob.y, 4)) { mover(&rob); rob.energy -= 0.15f; sim_total_dist += FL; sim_total_steps++; }
                    else break;
                    if (fp) fprintf(fp, "%d %d %d\n", rob.x, rob.y, rob.flag);
                }

                if (rob.flag == 0)
                {
                    int picked = 0;
                    if ((rob.y>=348&&rob.y<=448)&&(rob.x>=219&&rob.x<=266)&&rem[0]>0) picked = 1;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=424&&rob.x<=471)&&rem[1]>0) picked = 2;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=555&&rob.x<=602)&&rem[1]>0) picked = 2;
                    else if ((rob.y>=348&&rob.y<=448)&&(rob.x>=760&&rob.x<=807)&&rem[2]>0) picked = 3;
                    if (picked > 0)
                    {
                        rob.flag = picked;
                        item_out(shhp, picked); update_shelf(picked, shhp);
                        draw_robot_ex(rob.x, rob.y, picked, 1, (int)rob.energy, 0);
                        draw_hand_hud((int)rob.energy, picked, rem, 1, turbo);
                        if (fp) fprintf(fp, "%d %d %d\n", rob.x, rob.y, picked);
                    }
                }
                if (rem[0]==0 && rem[1]==0 && rem[2]==0 && rob.flag==0)
                {
                    if (fp) { fclose(fp); fp = NULL; } if (shhp) { free_shelf(shhp); shhp = NULL; }
                    draw_toast(240, 340, 760, 412, "全部手动出库任务完成！可点击回放查看。", 1);
                    delay(1100); break;
                }
                delay(14);
            }
            mouse_on(mouse);
        }
        delay(10);
    }
}
