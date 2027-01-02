#include "allfunc.h"

/* ================= LanGYou Archive 复古像素硬边绘图原语 ================= */

void draw_dotgrid_bg(void)
{
    SVGA_draw_dotgrid_bg();
}

void draw_round_rect(int x1, int y1, int x2, int y2, int r, unsigned int color)
{
    /* 紧凑像素风格圆角：1-2px 像素切角 */
    (void)r;
    bar1(x1, y1, x2, y2, color);
}

void draw_round_border(int x1, int y1, int x2, int y2, int r, unsigned int color)
{
    (void)r;
    bar2(x1, y1, x2, y2, color);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, color);
}

/* 标志性 LanGYou 卡片：2px 深海蓝描边 + 4px 硬偏移像素阴影 */
void draw_card(int x1, int y1, int x2, int y2, int r, unsigned int bg, unsigned int border)
{
    (void)r;
    bar1(x1 + 4, y1 + 4, x2 + 4, y2 + 4, COL_SHADOW);
    bar1(x1, y1, x2, y2, bg);
    bar2(x1, y1, x2, y2, border);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, border);
}

/* 招牌 3D 硬件按键按钮：顶部高光斜角 + 底部厚重暗面 + 深蓝硬偏移阴影 */
void draw_ui_btn(int x1, int y1, int x2, int y2, int r, unsigned int bg, unsigned int border)
{
    unsigned int shade_col = COL_BORDER_SOFT;
    unsigned int hi_col = COL_WHITE;
    (void)r;

    if (bg == COL_PRIMARY || bg == COL_PRIMARY_HOV)
    {
        shade_col = COL_PRIMARY_DARK;
        hi_col = 0xFFF3;
    }
    else if (bg == COL_SUCCESS)
    {
        shade_col = COL_SUCCESS_DARK;
        hi_col = 0xBFBD;
    }
    else if (bg == COL_DANGER || bg == COL_DANGER_HOV)
    {
        shade_col = 0xB9C9;
        hi_col = 0xFD36;
    }
    else if (bg == COL_CYAN)
    {
        shade_col = 0x0A2D;
        hi_col = COL_SKY;
    }
    else if (bg == COL_CYAN_SOFT || bg == COL_SIDEBAR_ACT)
    {
        shade_col = 0xB679;
        hi_col = COL_WHITE;
    }

    bar1(x1 + 3, y1 + 3, x2 + 3, y2 + 3, COL_SHADOW_DARK);
    bar1(x1, y1, x2, y2, bg);
    /* 顶部/左侧 2px 高光 */
    Line1(x1 + 2, y1 + 2, x2 - 2, y1 + 2, hi_col);
    Line1(x1 + 2, y1 + 3, x2 - 2, y1 + 3, hi_col);
    /* 底部 4px 立体按键厚度边 */
    bar1(x1 + 2, y2 - 5, x2 - 2, y2 - 2, shade_col);
    /* 2px 硬描边 */
    bar2(x1, y1, x2, y2, border == COL_BORDER_SOFT ? COL_BORDER : border);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, border == COL_BORDER_SOFT ? COL_BORDER : border);
}

void draw_pill_btn(int x1, int y1, int x2, int y2, unsigned int bg, unsigned int border, int hover)
{
    int dy = hover ? -1 : 0;
    (void)border;
    draw_ui_btn(x1, y1 + dy, x2, y2 + dy, 3, bg, COL_BORDER);
}

void draw_pixel_sailboat_small(int x, int y)
{
    /* 智能仓储迷你货箱/AGV 像素徽标（沿用复古硬边像素语法） */
    bar1(x + 1, y + 1, x + 16, y + 15, COL_PRIMARY);
    bar1(x + 2, y + 2, x + 15, y + 4, 0xFFF3);
    bar1(x + 2, y + 11, x + 15, y + 14, COL_PRIMARY_DARK);
    bar1(x + 7, y + 2, x + 10, y + 14, COL_WHITE);
    bar1(x + 2, y + 7, x + 15, y + 9, COL_WHITE);
    bar2(x + 1, y + 1, x + 16, y + 15, COL_BORDER);
}

void draw_toast(int x1, int y1, int x2, int y2, char *msg, int type)
{
    unsigned int bg = COL_CYAN_SOFT;
    unsigned int fg = COL_TEXT_DARK;
    unsigned int bar_c = COL_CYAN;
    int len = (int)strlen(msg);
    int tx, ty;

    if (type == 1)      { bg = COL_SUCCESS_BG; bar_c = COL_SUCCESS; fg = COL_TEXT_DARK; }
    else if (type == 2) { bg = COL_DANGER_BG;  bar_c = COL_DANGER;  fg = COL_TEXT_DARK; }
    else if (type == 3) { bg = COL_WARN_BG;    bar_c = COL_PRIMARY; fg = COL_TEXT_DARK; }

    bar1(x1 + 3, y1 + 3, x2 + 3, y2 + 3, COL_SHADOW);
    bar1(x1, y1, x2, y2, bg);
    bar1(x1 + 2, y1 + 2, x1 + 8, y2 - 2, bar_c);
    bar2(x1, y1, x2, y2, COL_BORDER);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, COL_BORDER);

    tx = x1 + ((x2 - x1) - len * 8) / 2;
    if (tx < x1 + 16) tx = x1 + 16;
    ty = y1 + ((y2 - y1) - 16) / 2;
    prt_hz16_asc16_size(tx, ty, 1, 1, msg, fg, "HZK\\HZK16");
}

void draw_progress_bar(int x, int y, int w, int h, int percent, unsigned int fill_col)
{
    int fw;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    bar1(x, y, x + w, y + h, COL_BG_CANVAS);
    fw = (int)((long)(w - 4) * percent / 100L);
    if (fw > 0)
    {
        bar1(x + 2, y + 2, x + 2 + fw, y + h - 2, fill_col);
    }
    bar2(x, y, x + w, y + h, COL_BORDER);
}

/* ================= 输入框与模态确认框 ================= */

void draw_commoninput(int x, int y, int len, char *s)
{
    draw_input_box(x, y - 48, x + len, y, 0);
    if (s != NULL && s[0] != '\0')
    {
        prt_hz16_asc16_size(x + 14, y - 32, 1, 1, s, COL_TEXT_SUB, "HZK\\HZK16");
    }
}

void draw_input_box(int x1, int y1, int x2, int y2, int focused)
{
    bar1(x1, y1, x2, y2, focused ? COL_WHITE : COL_BG_LIGHT);
    bar2(x1, y1, x2, y2, focused ? COL_CYAN : COL_BORDER);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, focused ? COL_CYAN : COL_BORDER);
    if (focused)
    {
        bar1(x1 + 2, y2 - 4, x2 - 2, y2 - 2, COL_PRIMARY);
    }
}

void put_inputline(int x, int y, int len)
{
    draw_input_box(x, y - 48, x + len, y, 1);
}

void draw_button(int x1, int y1, int x2, int y2)
{
    draw_ui_btn(x1, y1, x2, y2, 3, COL_PRIMARY, COL_BORDER);
}

void draw_return_comfirm(int i)
{
    int x1 = 286, y1 = 240, x2 = 738, y2 = 502;
    draw_card(x1, y1, x2, y2, 3, COL_WHITE, COL_BORDER);
    bar1(x1 + 2, y1 + 2, x2 - 2, y1 + 48, COL_CYAN_SOFT);
    Line1(x1, y1 + 48, x2, y1 + 48, COL_BORDER);
    Line1(x1, y1 + 49, x2, y1 + 49, COL_BORDER);
    draw_pixel_sailboat_small(x1 + 18, y1 + 16);
    prt_hz16_asc16_size(x1 + 46, y1 + 17, 1, 1, "系统操作确认", COL_TEXT_DARK, "HZK\\HZK16");

    bar1(x1 + 30, y1 + 80, x1 + 66, y1 + 116, (i == 1) ? COL_DANGER : COL_PRIMARY);
    bar2(x1 + 30, y1 + 80, x1 + 66, y1 + 116, COL_BORDER);
    put_asc16_size(x1 + 40, y1 + 84, 2, 2, "!", COL_TEXT_DARK);

    if (i == 0)
    {
        puthz(x1 + 88, y1 + 78, "返回登录界面？", 24, 24, COL_TEXT_DARK);
        prt_hz16_asc16_size(x1 + 88, y1 + 112, 1, 1, "当前会话统计与临时记录将重置", COL_TEXT_SUB, "HZK\\HZK16");
    }
    else if (i == 1)
    {
        puthz(x1 + 88, y1 + 78, "安全退出系统？", 24, 24, COL_TEXT_DARK);
        prt_hz16_asc16_size(x1 + 88, y1 + 112, 1, 1, "将清理临时文件并返回命令行", COL_TEXT_SUB, "HZK\\HZK16");
    }
    else if (i == 2)
    {
        puthz(x1 + 88, y1 + 78, "生成分析报告？", 24, 24, COL_TEXT_DARK);
        prt_hz16_asc16_size(x1 + 88, y1 + 112, 1, 1, "查看出入库统计与 AGV 效能数据", COL_TEXT_SUB, "HZK\\HZK16");
    }

    draw_ui_btn(336, 420, 474, 470, 3, (i == 1) ? COL_DANGER : COL_PRIMARY, COL_BORDER);
    puthz(380, 431, "确定", 24, 24, (i == 1) ? COL_WHITE : COL_TEXT_DARK);

    draw_ui_btn(548, 420, 686, 470, 3, COL_WHITE, COL_BORDER);
    puthz(592, 431, "取消", 24, 24, COL_TEXT_DARK);
}

int confirm_dialog(int type)
{
    int hov = 0, new_hov, key;

    mouse_off(&mouse);
    draw_return_comfirm(type);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);

        new_hov = 0;
        if (MouseIn(336, 420, 474, 470)) new_hov = 1;
        else if (MouseIn(548, 420, 686, 470)) new_hov = 2;

        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov == 1 || new_hov == 1)
            {
                draw_ui_btn(336, 420, 474, 470, 3,
                            (type == 1) ? (new_hov == 1 ? COL_DANGER_HOV : COL_DANGER)
                                        : (new_hov == 1 ? COL_PRIMARY_HOV : COL_PRIMARY),
                            COL_BORDER);
                puthz(380, 431, "确定", 24, 24, (type == 1) ? COL_WHITE : COL_TEXT_DARK);
            }
            if (hov == 2 || new_hov == 2)
            {
                draw_ui_btn(548, 420, 686, 470, 3,
                            new_hov == 2 ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
                puthz(592, 431, "取消", 24, 24, COL_TEXT_DARK);
            }
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(336, 420, 474, 470)) return 1;
        if (mouse_click(548, 420, 686, 470)) return 0;
        if (kbhit())
        {
            key = getch();
            if (key == 0x1B) return 0;
            if (key == 0x0D) return 1;
        }
        delay(10);
    }
}

void show_gb(int x, int y)
{
    bar1(x, y - 2, x + 2, y + 26, COL_CYAN);
}

void draw_showbox(int x, int y)
{
    draw_card(x, y, x + 213, y + 128, 3, COL_WHITE, COL_BORDER);
}

/* ================= 精致像素 AGV 与双层货箱 ================= */

void draw_robot_ex(int x, int y, int flag, int id, int battery, int state)
{
    unsigned int cargo_col = 0, cargo_dark = 0;
    unsigned int led_col = COL_SUCCESS, bat_col = COL_SUCCESS;
    int bw;
    char idstr[4];

    if (battery < 0) battery = 0;
    if (battery > 100) battery = 100;

    /* 轮胎 */
    bar1(x - 24, y - 16, x - 20, y - 5, COL_ROBOT_DARK);
    bar1(x - 24, y + 5,  x - 20, y + 16, COL_ROBOT_DARK);
    bar1(x + 20, y - 16, x + 24, y - 5, COL_ROBOT_DARK);
    bar1(x + 20, y + 5,  x + 24, y + 16, COL_ROBOT_DARK);

    /* 硬描边深海蓝像素底盘 */
    bar1(x - 21, y - 21, x + 21, y + 21, COL_ROBOT_BODY);
    bar2(x - 21, y - 21, x + 21, y + 21, COL_ROBOT_DARK);
    bar2(x - 20, y - 20, x + 20, y + 20, COL_ROBOT_DARK);
    Line1(x - 16, y - 18, x + 16, y - 18, state == 2 ? COL_SUCCESS : COL_ROBOT_TRIM);

    /* 状态指示灯 */
    if (state == 2) led_col = COL_SKY;
    else if (state == 1 || battery < 30) led_col = COL_DANGER;
    else led_col = COL_SUCCESS;
    bar1(x - 16, y - 15, x - 11, y - 10, led_col);

    /* 迷你电量条 */
    if (battery < 30) bat_col = COL_DANGER;
    else if (battery < 60) bat_col = COL_PRIMARY;
    bar1(x - 7, y - 15, x + 16, y - 10, COL_ROBOT_DARK);
    bw = (int)((long)21 * battery / 100L);
    if (bw > 0) bar1(x - 6, y - 14, x - 6 + bw, y - 11, bat_col);

    /* 承载货箱或编号托盘 */
    if (flag >= 1 && flag <= 3)
    {
        if (flag == 1)      { cargo_col = COL_CARGO1; cargo_dark = COL_CARGO1_TOP; }
        else if (flag == 2) { cargo_col = COL_CARGO2; cargo_dark = COL_CARGO2_TOP; }
        else                { cargo_col = COL_CARGO3; cargo_dark = COL_CARGO3_TOP; }

        bar1(x - 13, y - 5, x + 13, y + 16, cargo_col);
        bar1(x - 12, y + 12, x + 12, y + 15, cargo_dark);
        bar1(x - 12, y + 3, x + 12, y + 6, COL_WHITE);
        bar1(x - 1, y - 4, x + 1, y + 15, COL_WHITE);
        bar2(x - 13, y - 5, x + 13, y + 16, COL_BORDER);
    }
    else
    {
        bar1(x - 13, y - 5, x + 13, y + 15, COL_NAVY);
        bar2(x - 13, y - 5, x + 13, y + 15, COL_ROBOT_TRIM);
        if (id > 0 && id <= 9)
        {
            sprintf(idstr, "R%d", id);
            put_asc16_size(x - 8, y - 2, 1, 1, idstr, COL_PRIMARY);
        }
    }
}

void draw_robot(int x, int y, int flag)
{
    draw_robot_ex(x, y, flag, 0, 100, 0);
}

void draw_item(int x, int y, int type, int floor, int flag)
{
    int rx = x;
    int ry = y + IL * flag;
    unsigned int base_col = COL_CARGO1, top_col = COL_CARGO1_TOP;

    if (type == 1)      { base_col = COL_CARGO1; top_col = COL_CARGO1_TOP; }
    else if (type == 2) { base_col = COL_CARGO2; top_col = COL_CARGO2_TOP; }
    else if (type == 3) { base_col = COL_CARGO3; top_col = COL_CARGO3_TOP; }

    if (type >= 1 && type <= 3)
    {
        if (floor == 0)
        {
            bar1(rx - 28, ry - 28, rx + 28, ry + 28, base_col);
            bar1(rx - 26, ry + 20, rx + 26, ry + 26, top_col);
            bar1(rx - 26, ry - 2, rx + 26, ry + 2, COL_WHITE);
            bar1(rx - 2, ry - 26, rx + 2, ry + 26, COL_WHITE);
            bar2(rx - 28, ry - 28, rx + 28, ry + 28, COL_BORDER);
            bar2(rx - 27, ry - 27, rx + 27, ry + 27, COL_BORDER);
        }
        else if (floor == 1)
        {
            bar1(rx - 15, ry - 15, rx + 21, ry + 21, COL_SHADOW_DARK);
            bar1(rx - 18, ry - 18, rx + 18, ry + 18, top_col);
            bar2(rx - 18, ry - 18, rx + 18, ry + 18, COL_WHITE);
            put_asc16_size(rx - 4, ry - 8, 1, 1, "2", COL_WHITE);
        }
    }
    else if (type == -1)
    {
        bar1(rx - 32, ry - 32, rx + 32, ry + 32, COL_SHELF_BG);
        Line1(rx - 18, ry - 32, rx - 18, ry + 32, COL_GRID_LINE);
        Line1(rx + 18, ry - 32, rx + 18, ry + 32, COL_GRID_LINE);
    }
}

/* ================= 夏日海岸风矢量仓库地图 ================= */

static void draw_single_shelf_bg(int idx, int show_labels)
{
    int x1 = obs[idx].x1, y1 = obs[idx].y1;
    int x2 = obs[idx].x2, y2 = obs[idx].y2;
    int k, gy;
    unsigned int accent;
    char *lbl[3];
    lbl[0] = "一类"; lbl[1] = "二类"; lbl[2] = "三类";

    if (idx == 1) accent = COL_CARGO1;
    else if (idx == 2) accent = COL_CARGO2;
    else accent = COL_CARGO3;

    /* 硬偏移像素阴影 */
    bar1(x1 + 4, y1 + 4, x2 + 4, y2 + 4, COL_SHADOW);
    bar1(x1, y1, x2, y2, COL_SHELF_BG);

    for (k = 1; k < 5; k++)
    {
        gy = y1 + k * IL;
        Line1(x1, gy, x2, gy, COL_BORDER);
    }
    Line1(x1 + 24, y1 + 2, x1 + 24, y2 - 2, COL_GRID_LINE);
    Line1(x2 - 24, y1 + 2, x2 - 24, y2 - 2, COL_GRID_LINE);

    bar1(x1 + 2, y1 + 2, x2 - 2, y1 + 9, accent);
    bar2(x1, y1, x2, y2, COL_SHELF_FRAME);
    bar2(x1 + 1, y1 + 1, x2 - 1, y2 - 1, COL_SHELF_FRAME);

    /* 升降机对接槽（金黄硬边） */
    if (idx == 1)
    {
        bar1(x2, 370, x2 + 8, 426, COL_PRIMARY);
        bar2(x2, 370, x2 + 8, 426, COL_BORDER);
    }
    else if (idx == 2)
    {
        bar1(x1 - 8, 370, x1, 426, COL_PRIMARY);
        bar2(x1 - 8, 370, x1, 426, COL_BORDER);
        bar1(x2, 370, x2 + 8, 426, COL_PRIMARY);
        bar2(x2, 370, x2 + 8, 426, COL_BORDER);
    }
    else if (idx == 3)
    {
        bar1(x1 - 8, 370, x1, 426, COL_PRIMARY);
        bar2(x1 - 8, 370, x1, 426, COL_BORDER);
    }

    if (show_labels)
    {
        puthz(x1 + 18, y1 + 108, lbl[idx - 1], 24, 24, COL_TEXT_DARK);
        prt_hz16_asc16_size(x1 + 18, y1 + 200, 1, 1, "升降机", COL_CYAN, "HZK\\HZK16");
    }
}

static void draw_charge_bay(void)
{
    int x1 = obs[4].x1, y1 = obs[4].y1, x2 = obs[4].x2, y2 = obs[4].y2;
    draw_card(x1, y1, x2, y2, 3, COL_SUCCESS_BG, COL_BORDER);
    bar1(x1 + 16, (y1 + y2) / 2 - 5, x1 + 26, (y1 + y2) / 2 + 5, COL_SUCCESS);
    bar1(x2 - 26, (y1 + y2) / 2 - 5, x2 - 16, (y1 + y2) / 2 + 5, COL_SUCCESS);
    puthz(x1 + 66, y1 + 18, "智能充电站", 24, 24, COL_TEXT_DARK);
}

static void draw_io_dock(int clear_dock)
{
    int x1 = obs[6].x1, y1 = obs[6].y1, x2 = obs[6].x2, y2 = obs[6].y2;
    if (clear_dock)
    {
        bar1(x1, y1 - 8, x2, y2 + 4, COL_CYAN_SOFT);
        bar2(x1, y1 - 8, x2, y2 + 4, COL_BORDER);
        prt_hz16_asc16_size(x1 + 58, y1 - 26, 1, 1, "AGV 待命 / 装卸区", COL_TEXT_SUB, "HZK\\HZK16");
    }
    else
    {
        draw_card(x1, y1, x2, y2, 3, COL_CYAN_SOFT, COL_BORDER);
        puthz(x1 + 66, y1 + 18, "货物出入口", 24, 24, COL_TEXT_DARK);
    }
}

void draw_warehouse_map(int show_labels, int clear_dock)
{
    int x, y;
    bar1(101, 0, 923, 767, COL_BG_CANVAS);

    for (x = 128; x < 920; x += 32) Line1(x, 0, x, 767, COL_GRID_LINE);
    for (y = 32; y < 768; y += 32) Line1(101, y, 923, y, COL_GRID_LINE);

    Line1(340, 140, 340, 640, COL_BORDER_SOFT);
    Line1(686, 140, 686, 640, COL_BORDER_SOFT);
    Line1(260, 140, 766, 140, COL_BORDER_SOFT);
    Line1(260, 640, 766, 640, COL_BORDER_SOFT);

    draw_single_shelf_bg(1, show_labels);
    draw_single_shelf_bg(2, show_labels);
    draw_single_shelf_bg(3, show_labels);
    draw_charge_bay();
    draw_io_dock(clear_dock);
}

void restore_map_rect(int x1, int y1, int x2, int y2, int show_labels, int clear_dock)
{
    int gx, gy;
    if (x1 < 102) x1 = 102;
    if (y1 < 0) y1 = 0;
    if (x2 > 922) x2 = 922;
    if (y2 > 767) y2 = 767;
    if (x1 > x2 || y1 > y2) return;

    bar1(x1, y1, x2, y2, COL_BG_CANVAS);

    gx = ((x1 + 31) / 32) * 32;
    for (; gx <= x2; gx += 32)
        if (gx >= 128 && gx < 920) Line1(gx, y1, gx, y2, COL_GRID_LINE);
    gy = ((y1 + 31) / 32) * 32;
    for (; gy <= y2; gy += 32)
        if (gy >= 32 && gy < 768) Line1(x1, gy, x2, gy, COL_GRID_LINE);

    if (x1 <= 340 && x2 >= 340 && y2 >= 140 && y1 <= 640)
        Line1(340, y1 < 140 ? 140 : y1, 340, y2 > 640 ? 640 : y2, COL_BORDER_SOFT);
    if (x1 <= 686 && x2 >= 686 && y2 >= 140 && y1 <= 640)
        Line1(686, y1 < 140 ? 140 : y1, 686, y2 > 640 ? 640 : y2, COL_BORDER_SOFT);
    if (y1 <= 140 && y2 >= 140 && x2 >= 260 && x1 <= 766)
        Line1(x1 < 260 ? 260 : x1, 140, x2 > 766 ? 766 : x2, 140, COL_BORDER_SOFT);
    if (y1 <= 640 && y2 >= 640 && x2 >= 260 && x1 <= 766)
        Line1(x1 < 260 ? 260 : x1, 640, x2 > 766 ? 766 : x2, 640, COL_BORDER_SOFT);

    if (x2 >= obs[4].x1 - 4 && x1 <= obs[4].x2 + 6 && y2 >= obs[4].y1 - 4 && y1 <= obs[4].y2 + 6)
        draw_charge_bay();
    if (x2 >= obs[6].x1 - 4 && x1 <= obs[6].x2 + 6 && y2 >= obs[6].y1 - 30 && y1 <= obs[6].y2 + 8)
        draw_io_dock(clear_dock);

    if (y2 >= 368 && y1 <= 428)
    {
        if (x2 >= obs[1].x2 && x1 <= obs[1].x2 + 10) { bar1(obs[1].x2, 370, obs[1].x2 + 8, 426, COL_PRIMARY); bar2(obs[1].x2, 370, obs[1].x2 + 8, 426, COL_BORDER); }
        if (x2 >= obs[2].x1 - 10 && x1 <= obs[2].x1) { bar1(obs[2].x1 - 8, 370, obs[2].x1, 426, COL_PRIMARY); bar2(obs[2].x1 - 8, 370, obs[2].x1, 426, COL_BORDER); }
        if (x2 >= obs[2].x2 && x1 <= obs[2].x2 + 10) { bar1(obs[2].x2, 370, obs[2].x2 + 8, 426, COL_PRIMARY); bar2(obs[2].x2, 370, obs[2].x2 + 8, 426, COL_BORDER); }
        if (x2 >= obs[3].x1 - 10 && x1 <= obs[3].x1) { bar1(obs[3].x1 - 8, 370, obs[3].x1, 426, COL_PRIMARY); bar2(obs[3].x1 - 8, 370, obs[3].x1, 426, COL_BORDER); }
    }
    (void)show_labels;
}

int export_screen_bmp(int x1, int y1, int x2, int y2, const char *filepath)
{
    int width = x2 - x1;
    int height = y2 - y1;
    int pad = (4 - (width * 3) % 4) % 4;
    long row_bytes = (long)width * 3L + pad;
    long img_size = row_bytes * (long)height;
    long file_size = 54L + img_size;
    unsigned char hdr[54];
    unsigned char far *rowbuf;
    FILE *fp;
    int i, j;
    unsigned int col;

    if (width <= 0 || height <= 0) return -1;
    fp = fopen(filepath, "wb");
    if (fp == NULL) return -1;

    rowbuf = (unsigned char far *)farmalloc((unsigned long)row_bytes);
    if (rowbuf == NULL) { fclose(fp); return -1; }

    memset(hdr, 0, 54);
    hdr[0] = 'B'; hdr[1] = 'M';
    hdr[2] = (unsigned char)(file_size & 0xFF);
    hdr[3] = (unsigned char)((file_size >> 8) & 0xFF);
    hdr[4] = (unsigned char)((file_size >> 16) & 0xFF);
    hdr[5] = (unsigned char)((file_size >> 24) & 0xFF);
    hdr[10] = 54; hdr[14] = 40;
    hdr[18] = (unsigned char)(width & 0xFF);
    hdr[19] = (unsigned char)((width >> 8) & 0xFF);
    hdr[22] = (unsigned char)(height & 0xFF);
    hdr[23] = (unsigned char)((height >> 8) & 0xFF);
    hdr[26] = 1; hdr[28] = 24;
    hdr[34] = (unsigned char)(img_size & 0xFF);
    hdr[35] = (unsigned char)((img_size >> 8) & 0xFF);
    hdr[36] = (unsigned char)((img_size >> 16) & 0xFF);
    hdr[37] = (unsigned char)((img_size >> 24) & 0xFF);
    fwrite(hdr, 1, 54, fp);

    for (i = height - 1; i >= 0; i--)
    {
        int k = 0;
        for (j = 0; j < width; j++)
        {
            col = Getpixel64k(x1 + j, y1 + i);
            rowbuf[k++] = (unsigned char)((col & 0x1F) << 3);
            rowbuf[k++] = (unsigned char)(((col >> 5) & 0x3F) << 2);
            rowbuf[k++] = (unsigned char)(((col >> 11) & 0x1F) << 3);
        }
        for (j = 0; j < pad; j++) rowbuf[k++] = 0;
        fwrite(rowbuf, 1, (size_t)row_bytes, fp);
    }
    farfree(rowbuf);
    fclose(fp);
    return 0;
}

/* ================= LanGYou Archive 暖奶白硬边侧边栏 ================= */

void draw_sidebar_item(int idx, int active, int hover)
{
    unsigned int bg, fg;
    int y1, y2;

    if (idx == 0)
    {
        bar1(0, 0, 99, 49, COL_WHITE);
        draw_ui_btn(8, 6, 92, 43, 3, hover ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
        puthz(26, 13, "返回", 24, 24, COL_TEXT_DARK);
        Line1(0, 49, 99, 49, COL_BORDER);
        return;
    }

    y1 = 50 + (idx - 1) * 87;
    y2 = y1 + 86;
    bar1(0, y1, 99, y2, COL_WHITE);

    if (idx == 8)
    {
        bg = hover ? COL_DANGER_BG : COL_WHITE;
        fg = COL_DANGER;
    }
    else if (active)
    {
        bg = COL_CYAN_SOFT;
        fg = COL_TEXT_DARK;
    }
    else if (hover)
    {
        bg = COL_WARN_BG;
        fg = COL_TEXT_DARK;
    }
    else
    {
        bg = COL_WHITE;
        fg = COL_TEXT_SUB;
    }

    if (bg != COL_WHITE)
    {
        bar1(6, y1 + 6, 93, y2 - 6, bg);
        bar2(6, y1 + 6, 93, y2 - 6, COL_BORDER);
    }
    if (active)
    {
        bar1(8, y2 - 11, 91, y2 - 7, COL_PRIMARY);
    }

    switch (idx)
    {
        case 1: puthz(26, y1 + 14, "工单", 24, 24, fg); puthz(26, y1 + 44, "调度", 24, 24, fg); break;
        case 2: puthz(26, y1 + 14, "设置", 24, 24, fg); puthz(26, y1 + 44, "人机", 24, 24, fg); break;
        case 3: puthz(26, y1 + 14, "设置", 24, 24, fg); puthz(26, y1 + 44, "货物", 24, 24, fg); break;
        case 4: puthz(26, y1 + 14, "监控", 24, 24, fg); puthz(26, y1 + 44, "热力", 24, 24, fg); break;
        case 5: puthz(26, y1 + 14, "调度", 24, 24, fg); puthz(26, y1 + 44, "仿真", 24, 24, fg); break;
        case 6: puthz(26, y1 + 14, "白板", 24, 24, fg); puthz(26, y1 + 44, "预览", 24, 24, fg); break;
        case 7: puthz(26, y1 + 14, "报告", 24, 24, fg); puthz(26, y1 + 44, "审计", 24, 24, fg); break;
        case 8: puthz(26, y1 + 14, "退出", 24, 24, fg); puthz(26, y1 + 44, "程序", 24, 24, fg); break;
    }
    Line1(12, y2, 88, y2, COL_BORDER_SOFT);
}

void draw_sidebar(int active_idx)
{
    int i;
    bar1(0, 0, 100, 767, COL_WHITE);
    for (i = 0; i <= 8; i++)
    {
        draw_sidebar_item(i, (i == active_idx && i > 0) ? 1 : 0, 0);
    }
    put_asc16_size(14, 750, 1, 1, "WMS v4.1", COL_TEXT_SUB);
    Line1(100, 0, 100, 767, COL_BORDER);
    Line1(101, 0, 101, 767, COL_BORDER);
}

void draw_mainselector(void)
{
    draw_sidebar(0);
}

int update_sidebar_hover(int active_idx, int *prev_hover)
{
    int cur = -1;
    if (mouse.x >= 0 && mouse.x <= 100)
    {
        if (mouse.y >= 0 && mouse.y < 50) cur = 0;
        else if (mouse.y >= 50 && mouse.y < 746) cur = 1 + (mouse.y - 50) / 87;
    }
    if (cur != *prev_hover)
    {
        mouse_off(&mouse);
        if (*prev_hover >= 0 && *prev_hover <= 8)
            draw_sidebar_item(*prev_hover, (*prev_hover == active_idx && *prev_hover > 0), 0);
        if (cur >= 0 && cur <= 8)
            draw_sidebar_item(cur, (cur == active_idx && cur > 0), 1);
        mouse_on(mouse);
        *prev_hover = cur;
    }
    return cur;
}
