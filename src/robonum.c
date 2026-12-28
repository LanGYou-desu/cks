#include "allfunc.h"

static void sync_robolist(int count, ROHEAD **rohp)
{
    if (*rohp != NULL && (*rohp)->length == count && (*rohp)->head != NULL) return;
    if (*rohp != NULL) free_robolist(*rohp);
    *rohp = init_robolist(count);
    *rohp = create_robolist(*rohp);
}

static void draw_robo_dynamic(int count)
{
    int i, px;
    char num[12];

    draw_ui_btn(198, 232, 258, 292, 10, count > 1 ? COL_PRIMARY : COL_GRID_LINE,
                count > 1 ? COL_PRIMARY : COL_BORDER);
    put_asc16_size(218, 246, 3, 3, "-", count > 1 ? COL_WHITE : COL_TEXT_SUB);

    draw_input_box(274, 232, 404, 292, 0);
    sprintf(num, "%d", count);
    put_asc16_size(328, 246, 3, 3, num, COL_TEXT_DARK);

    draw_ui_btn(420, 232, 480, 292, 10, count < 3 ? COL_PRIMARY : COL_GRID_LINE,
                count < 3 ? COL_PRIMARY : COL_BORDER);
    put_asc16_size(440, 246, 3, 3, "+", count < 3 ? COL_WHITE : COL_TEXT_SUB);

    for (i = 1; i <= 3; i++)
    {
        int x1 = 176 + (i - 1) * 140;
        int x2 = x1 + 124;
        int sel = (count == i);
        draw_card(x1, 334, x2, 404, 10, sel ? COL_CYAN_SOFT : COL_BG_LIGHT,
                  sel ? COL_PRIMARY : COL_BORDER);
        sprintf(num, "%d 台 AGV", i);
        prt_hz16_asc16_size(x1 + 26, 361, 1, 1, num, sel ? COL_PRIMARY : COL_TEXT_DARK, "HZK\\HZK16");
    }

    draw_round_rect(176, 476, 586, 610, 12, COL_BG_CANVAS);
    draw_round_border(176, 476, 586, 610, 12, COL_BORDER);
    for (i = 0; i < count; i++)
    {
        px = 250 + i * 130;
        draw_robot_ex(px, 534, 0, i + 1, 100, 0);
        sprintf(num, "AGV-%d", i + 1);
        put_asc16_size(px - 20, 572, 1, 1, num, COL_TEXT_DARK);
    }
}

void draw_robo_menu(void)
{
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    draw_sidebar(2);

    draw_card(126, 18, 988, 74, 12, COL_WHITE, COL_BORDER);
    puthz(148, 34, "设置调度机器人", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(720, 38, 1, 1, "支持 1-3 台 AGV 协同调度", COL_TEXT_SUB, "HZK\\HZK16");

    draw_card(142, 102, 616, 736, 14, COL_WHITE, COL_BORDER);
    puthz(176, 130, "启用机器人编队数量", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(176, 168, 1, 1, "可点击 +/- 增减、快捷卡片切换，或点击数字框直接输入", COL_TEXT_SUB, "HZK\\HZK16");
    Line1(176, 202, 586, 202, COL_GRID_LINE);

    puthz(176, 438, "当前编队预览", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(176, 636, 1, 1, "多台 AGV 自动分流避障，低于 30% 自动回充", COL_TEXT_SUB, "HZK\\HZK16");

    draw_card(644, 102, 986, 736, 14, COL_WHITE, COL_BORDER);
    puthz(732, 130, "机器人规格参数", 24, 24, COL_TEXT_DARK);
    Readbmp64k(698, 174, "image\\robot.bmp");

    draw_round_rect(668, 536, 962, 712, 12, COL_BG_LIGHT);
    draw_round_border(668, 536, 962, 712, 12, COL_GRID_LINE);
    prt_hz16_asc16_size(686, 558, 1, 1, "型号: CKS-AGV Pro", COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(686, 592, 1, 1, "算法: 64x48 栅格最短路径", COL_TEXT_SUB, "HZK\\HZK16");
    prt_hz16_asc16_size(686, 626, 1, 1, "续航: 满电 100% / 自动回充", COL_TEXT_SUB, "HZK\\HZK16");
    prt_hz16_asc16_size(686, 660, 1, 1, "载重: 标准双层货箱 x 1", COL_TEXT_SUB, "HZK\\HZK16");
}

int robo_menu(int *flag, int *robonum, ROHEAD **rohp)
{
    char temp[10];
    int side_hov = -1, val, i;

    if (*robonum < 1 || *robonum > 3) *robonum = 1;
    sync_robolist(*robonum, rohp);

    mouse_off(&mouse);
    draw_robo_menu();
    draw_robo_dynamic(*robonum);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(2, &side_hov);

        if (mouse_click(198, 232, 258, 292) && *robonum > 1)
        {
            (*robonum)--;
            sync_robolist(*robonum, rohp);
            mouse_off(&mouse);
            draw_robo_dynamic(*robonum);
            draw_toast(176, 678, 586, 716, "已更新 AGV 编队数量！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(420, 232, 480, 292) && *robonum < 3)
        {
            (*robonum)++;
            sync_robolist(*robonum, rohp);
            mouse_off(&mouse);
            draw_robo_dynamic(*robonum);
            draw_toast(176, 678, 586, 716, "已更新 AGV 编队数量！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(274, 232, 404, 292))
        {
            temp[0] = '\0';
            mouse_off(&mouse);
            draw_input_box(274, 232, 404, 292, 1);
            input(290, 236, temp, 2, 274, 232, 404, 292);
            val = atoi(temp);
            if (val >= 1 && val <= 3)
            {
                *robonum = val;
                sync_robolist(*robonum, rohp);
                draw_robo_dynamic(*robonum);
                draw_toast(176, 678, 586, 716, "机器人数量设置成功！", 1);
            }
            else
            {
                draw_robo_dynamic(*robonum);
                draw_toast(176, 678, 586, 716, "请输入 1 到 3 之间的有效数字！", 2);
            }
            mouse_on(mouse);
        }

        for (i = 1; i <= 3; i++)
        {
            int x1 = 176 + (i - 1) * 140;
            if (mouse_click(x1, 334, x1 + 124, 404))
            {
                *robonum = i;
                sync_robolist(*robonum, rohp);
                mouse_off(&mouse);
                draw_robo_dynamic(*robonum);
                draw_toast(176, 678, 586, 716, "已切换 AGV 编队配置！", 1);
                mouse_on(mouse);
            }
        }

        if (mouse_click(0, 0, 100, 50))         { *flag = 3;  return 0; }
        else if (mouse_click(0, 137, 100, 223)) { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310)) { *flag = 5;  return 0; }
        else if (mouse_click(0, 311, 100, 397)) { *flag = 6;  return 0; }
        else if (mouse_click(0, 398, 100, 484)) { *flag = 7;  return 0; }
        else if (mouse_click(0, 485, 100, 571)) { *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658)) { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_robo_menu(); draw_robo_dynamic(*robonum); mouse_on(mouse);
            side_hov = -1;
        }
        delay(10);
    }
}

char* itoa(int value, char* string, int radix)
{
    char tmp[33];
    char* tp = tmp;
    int i, sign;
    unsigned v;
    char* sp;
    if (radix > 36 || radix <= 1) return 0;
    sign = (radix == 10 && value < 0);
    v = sign ? (unsigned)(-value) : (unsigned)value;
    while (v || tp == tmp)
    {
        i = (int)(v % (unsigned)radix);
        v = v / (unsigned)radix;
        *tp++ = (char)((i < 10) ? (i + '0') : (i + 'a' - 10));
    }
    if (string == 0) string = (char*)malloc((size_t)((tp - tmp) + sign + 1));
    sp = string;
    if (sign) *sp++ = '-';
    while (tp > tmp) *sp++ = *--tp;
    *sp = '\0';
    return string;
}
