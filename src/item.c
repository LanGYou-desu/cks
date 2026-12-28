#include "allfunc.h"

static void draw_cargo_cards(int *item)
{
    int i, x1, stock;
    char buf[32];
    unsigned int cols[3];
    char *names[3];
    cols[0] = COL_CARGO1; cols[1] = COL_CARGO2; cols[2] = COL_CARGO3;
    names[0] = "一类货物"; names[1] = "二类货物"; names[2] = "三类货物";

    for (i = 0; i < 3; i++)
    {
        x1 = 136 + i * 290;
        stock = statistics_in[i] - statistics_out[i];
        if (stock < 0) stock = 0;

        draw_card(x1, 102, x1 + 272, 434, 14, COL_WHITE, COL_BORDER);
        draw_round_rect(x1 + 1, 103, x1 + 271, 111, 6, cols[i]);
        bar1(x1 + 1, 107, x1 + 271, 111, cols[i]);

        draw_round_rect(x1 + 22, 134, x1 + 64, 176, 8, cols[i]);
        Line1(x1 + 26, 155, x1 + 60, 155, COL_WHITE);
        Line1(x1 + 43, 138, x1 + 43, 172, COL_WHITE);

        puthz(x1 + 80, 136, names[i], 24, 24, COL_TEXT_DARK);
        sprintf(buf, "当前在库: %d / 10", stock);
        prt_hz16_asc16_size(x1 + 80, 168, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");

        Line1(x1 + 20, 200, x1 + 252, 200, COL_GRID_LINE);
        prt_hz16_asc16_size(x1 + 22, 218, 1, 1, "本次任务搬运数量 (0-10)", COL_TEXT_SUB, "HZK\\HZK16");

        draw_ui_btn(x1 + 22, 254, x1 + 74, 306, 10, item[i] > 0 ? COL_PRIMARY : COL_GRID_LINE,
                    item[i] > 0 ? COL_PRIMARY : COL_BORDER);
        put_asc16_size(x1 + 38, 264, 3, 3, "-", item[i] > 0 ? COL_WHITE : COL_TEXT_SUB);

        draw_input_box(x1 + 86, 254, x1 + 186, 306, 0);
        sprintf(buf, "%d", item[i]);
        put_asc16_size(x1 + (item[i] >= 10 ? 112 : 126), 264, 3, 3, buf, COL_TEXT_DARK);

        draw_ui_btn(x1 + 198, 254, x1 + 250, 306, 10, item[i] < 10 ? COL_PRIMARY : COL_GRID_LINE,
                    item[i] < 10 ? COL_PRIMARY : COL_BORDER);
        put_asc16_size(x1 + 214, 264, 3, 3, "+", item[i] < 10 ? COL_WHITE : COL_TEXT_SUB);

        draw_progress_bar(x1 + 22, 340, 228, 12, item[i] * 10, cols[i]);
        sprintf(buf, "货架负载占比: %d0%%", item[i]);
        prt_hz16_asc16_size(x1 + 22, 368, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
    }

    bar1(442, 536, 964, 578, COL_WHITE);
    sprintf(buf, "本次模拟任务合计: %d 件货箱", item[0] + item[1] + item[2]);
    prt_hz16_asc16_size(448, 548, 1, 1, buf, COL_PRIMARY, "HZK\\HZK16");
}

void draw_item_menu(void)
{
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    draw_sidebar(3);

    draw_card(126, 18, 988, 74, 12, COL_WHITE, COL_BORDER);
    puthz(148, 34, "设置搬运货物", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(680, 38, 1, 1, "单货架支持双层堆叠，容量 10 件", COL_TEXT_SUB, "HZK\\HZK16");

    draw_card(136, 462, 986, 738, 14, COL_WHITE, COL_BORDER);
    Readbmp64k(174, 492, "image\\box.bmp");

    puthz(448, 492, "快捷任务预设", 24, 24, COL_TEXT_DARK);

    draw_ui_btn(448, 598, 612, 650, 10, COL_PRIMARY, COL_PRIMARY);
    prt_hz16_asc16_size(474, 616, 1, 1, "标准 (2/2/2)", COL_WHITE, "HZK\\HZK16");

    draw_ui_btn(630, 598, 794, 650, 10, COL_SUCCESS, COL_SUCCESS);
    prt_hz16_asc16_size(656, 616, 1, 1, "高载 (5/5/5)", COL_WHITE, "HZK\\HZK16");

    draw_ui_btn(812, 598, 956, 650, 10, COL_BG_LIGHT, COL_BORDER);
    prt_hz16_asc16_size(842, 616, 1, 1, "全部清零", COL_TEXT_DARK, "HZK\\HZK16");
}

static void sync_shelf(SHHEAD **shhp, int *item)
{
    if (*shhp != NULL) free_shelf(*shhp);
    *shhp = init_shelflist();
    *shhp = create_shelflist(*shhp, item);
}

int item_menu(int *flag, int *item, SHHEAD **shhp)
{
    int i, x1, val, side_hov = -1;
    char temp[10];

    for (i = 0; i < 3; i++)
        if (item[i] > 10 || item[i] < 0) item[i] = 0;

    mouse_off(&mouse);
    draw_item_menu();
    draw_cargo_cards(item);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(3, &side_hov);

        for (i = 0; i < 3; i++)
        {
            x1 = 136 + i * 290;
            if (mouse_click(x1 + 22, 254, x1 + 74, 306) && item[i] > 0)
            {
                item[i]--;
                mouse_off(&mouse); draw_cargo_cards(item);
                draw_toast(448, 672, 956, 712, "货物数量已更新！", 1);
                mouse_on(mouse);
            }
            else if (mouse_click(x1 + 198, 254, x1 + 250, 306) && item[i] < 10)
            {
                item[i]++;
                mouse_off(&mouse); draw_cargo_cards(item);
                draw_toast(448, 672, 956, 712, "货物数量已更新！", 1);
                mouse_on(mouse);
            }
            else if (mouse_click(x1 + 86, 254, x1 + 186, 306))
            {
                temp[0] = '\0';
                mouse_off(&mouse);
                draw_input_box(x1 + 86, 254, x1 + 186, 306, 1);
                input(x1 + 94, 258, temp, 2, x1 + 86, 254, x1 + 186, 306);
                val = atoi(temp);
                if (val >= 0 && val <= 10)
                {
                    item[i] = val;
                    draw_cargo_cards(item);
                    draw_toast(448, 672, 956, 712, "货物数量设置成功！", 1);
                }
                else
                {
                    draw_cargo_cards(item);
                    draw_toast(448, 672, 956, 712, "请输入 0 到 10 之间的有效数字！", 2);
                }
                mouse_on(mouse);
            }
        }

        if (mouse_click(448, 598, 612, 650))
        {
            item[0] = 2; item[1] = 2; item[2] = 2;
            mouse_off(&mouse); draw_cargo_cards(item);
            draw_toast(448, 672, 956, 712, "已应用标准方案 (2 / 2 / 2)", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(630, 598, 794, 650))
        {
            item[0] = 5; item[1] = 5; item[2] = 5;
            mouse_off(&mouse); draw_cargo_cards(item);
            draw_toast(448, 672, 956, 712, "已应用高载方案 (5 / 5 / 5)", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(812, 598, 956, 650))
        {
            item[0] = 0; item[1] = 0; item[2] = 0;
            mouse_off(&mouse); draw_cargo_cards(item);
            draw_toast(448, 672, 956, 712, "已清零全部待搬运货物", 3);
            mouse_on(mouse);
        }

        if (mouse_click(0, 0, 100, 50))         { sync_shelf(shhp, item); *flag = 3;  return 0; }
        else if (mouse_click(0, 50, 100, 136))  { sync_shelf(shhp, item); *flag = 15; return 0; }
        else if (mouse_click(0, 137, 100, 223)) { sync_shelf(shhp, item); *flag = 4;  return 0; }
        else if (mouse_click(0, 311, 100, 397)) { sync_shelf(shhp, item); *flag = 6;  return 0; }
        else if (mouse_click(0, 398, 100, 484)) { sync_shelf(shhp, item); *flag = 7;  return 0; }
        else if (mouse_click(0, 485, 100, 571)) { sync_shelf(shhp, item); *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658)) { sync_shelf(shhp, item); *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_item_menu(); draw_cargo_cards(item); mouse_on(mouse);
            side_hov = -1;
        }
        delay(10);
    }
}
