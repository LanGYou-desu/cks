#include "allfunc.h"

static void draw_palette_bar(int sel_col_idx, int brush_sz)
{
    int i, y1;
    unsigned int sw[5];
    char *lbl[5];
    char *sz_lbl[3];
    sw[0] = COL_NAVY; sw[1] = COL_BG_CANVAS; sw[2] = COL_DANGER;
    sw[3] = COL_SUCCESS; sw[4] = COL_PRIMARY;
    lbl[0] = "黑笔"; lbl[1] = "橡皮"; lbl[2] = "红笔"; lbl[3] = "绿笔"; lbl[4] = "蓝笔";
    sz_lbl[0] = "细"; sz_lbl[1] = "中"; sz_lbl[2] = "粗";

    bar1(924, 0, 1023, 767, COL_WHITE);
    Line1(924, 0, 924, 767, COL_BORDER);
    prt_hz16_asc16_size(942, 16, 1, 1, "标注工具", COL_TEXT_DARK, "HZK\\HZK16");
    Line1(934, 40, 1014, 40, COL_GRID_LINE);

    for (i = 0; i < 5; i++)
    {
        y1 = 50 + i * 84;
        draw_round_rect(934, y1, 1014, y1 + 72, 10,
                        sel_col_idx == i ? COL_CYAN_SOFT : COL_BG_LIGHT);
        draw_round_border(934, y1, 1014, y1 + 72, 10,
                          sel_col_idx == i ? COL_PRIMARY : COL_GRID_LINE);
        draw_round_rect(948, y1 + 10, 1000, y1 + 42, 6, sw[i]);
        draw_round_border(948, y1 + 10, 1000, y1 + 42, 6, COL_BORDER);
        prt_hz16_asc16_size(956, y1 + 48, 1, 1, lbl[i],
                            sel_col_idx == i ? COL_PRIMARY : COL_TEXT_DARK, "HZK\\HZK16");
    }

    prt_hz16_asc16_size(942, 482, 1, 1, "笔触粗细", COL_TEXT_SUB, "HZK\\HZK16");
    for (i = 0; i < 3; i++)
    {
        int x1 = 932 + i * 30;
        int act = (brush_sz == i);
        draw_round_rect(x1, 508, x1 + 26, 542, 6, act ? COL_PRIMARY : COL_BG_LIGHT);
        draw_round_border(x1, 508, x1 + 26, 542, 6, act ? COL_PRIMARY : COL_BORDER);
        prt_hz16_asc16_size(x1 + 5, 517, 1, 1, sz_lbl[i], act ? COL_WHITE : COL_TEXT_DARK, "HZK\\HZK16");
    }

    /* 拓展功能：一键导出当前平面图截图 */
    draw_ui_btn(934, 574, 1014, 640, 10, COL_PRIMARY, COL_PRIMARY);
    prt_hz16_asc16_size(958, 588, 1, 1, "保存", COL_WHITE, "HZK\\HZK16");
    prt_hz16_asc16_size(958, 612, 1, 1, "截图", COL_WHITE, "HZK\\HZK16");

    draw_ui_btn(934, 658, 1014, 724, 10, COL_DANGER_BG, COL_DANGER);
    prt_hz16_asc16_size(958, 672, 1, 1, "清空", COL_DANGER, "HZK\\HZK16");
    prt_hz16_asc16_size(958, 696, 1, 1, "标注", COL_DANGER, "HZK\\HZK16");
}

void draw_map_preview(void)
{
    bar1(0, 0, 1023, 767, COL_BG_CANVAS);
    draw_warehouse_map(1, 0);
    draw_sidebar(6);
    draw_palette_bar(0, 1);
    prt_hz16_asc16_size(116, 12, 1, 1, "按住左键规划路线，点击右侧 [保存截图] 可导出 BMP 方案图", COL_TEXT_SUB, "HZK\\HZK16");
}

int map_preview(int *flag)
{
    unsigned int colors[5];
    int radii[3] = {2, 4, 7};
    int sel_col = 0, brush_sz = 1, side_hov = -1;
    int drawing = 0, px = 0, py = 0, i, y1;

    colors[0] = COL_NAVY; colors[1] = COL_BG_CANVAS;
    colors[2] = COL_DANGER; colors[3] = COL_SUCCESS; colors[4] = COL_PRIMARY;

    mouse_off(&mouse);
    draw_map_preview();
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(6, &side_hov);

        if (MouseIn(106, 4, 918, 762) && (mouse.key & 1))
        {
            mouse_off(&mouse);
            if (!drawing) { px = mouse.x; py = mouse.y; drawing = 1; }
            if (sel_col == 1)
                restore_map_rect(mouse.x - 14, mouse.y - 14, mouse.x + 14, mouse.y + 14, 1, 0);
            else
                Line_Thick(px, py, mouse.x, mouse.y, radii[brush_sz], colors[sel_col]);
            px = mouse.x; py = mouse.y;
            mouse_on(mouse);
        }
        else drawing = 0;

        for (i = 0; i < 5; i++)
        {
            y1 = 50 + i * 84;
            if (mouse_click(934, y1, 1014, y1 + 72))
            {
                sel_col = i;
                mouse_off(&mouse); draw_palette_bar(sel_col, brush_sz); mouse_on(mouse);
            }
        }
        for (i = 0; i < 3; i++)
        {
            int x1 = 932 + i * 30;
            if (mouse_click(x1, 508, x1 + 26, 542))
            {
                brush_sz = i;
                mouse_off(&mouse); draw_palette_bar(sel_col, brush_sz); mouse_on(mouse);
            }
        }

        /* 导出规划图截图 */
        if (mouse_click(934, 574, 1014, 640))
        {
            mouse_off(&mouse);
            if (export_screen_bmp(101, 0, 923, 767, "report\\MAPSNAP.BMP") == 0)
                draw_toast(240, 4, 784, 38, "方案截图已导出至 report\\MAPSNAP.BMP！", 1);
            else
                draw_toast(240, 4, 784, 38, "截图导出失败，请检查磁盘空间！", 2);
            mouse_on(mouse);
        }
        /* 清空标注 */
        else if (mouse_click(934, 658, 1014, 724))
        {
            mouse_off(&mouse);
            draw_warehouse_map(1, 0);
            draw_toast(240, 4, 784, 38, "已清空全部画布标注！", 0);
            mouse_on(mouse);
        }

        if (mouse_click(0, 0, 100, 50))         { *flag = 3;  return 0; }
        else if (mouse_click(0, 50, 100, 136))  { *flag = 15; return 0; }
        else if (mouse_click(0, 137, 100, 223)) { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310)) { *flag = 5;  return 0; }
        else if (mouse_click(0, 311, 100, 397)) { *flag = 6;  return 0; }
        else if (mouse_click(0, 398, 100, 484)) { *flag = 7;  return 0; }
        else if (mouse_click(0, 572, 100, 658)) { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_map_preview(); mouse_on(mouse);
            side_hov = -1;
        }
        delay(5);
    }
}
