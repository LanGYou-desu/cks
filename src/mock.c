#include "allfunc.h"

int auto_flag = 1;

static void draw_mock_btn(int id, int is_auto, int active)
{
    if (id == 1)
    {
        draw_pill_btn(310, 356, 770, 428,
                      is_auto ? (active ? COL_PRIMARY_HOV : COL_PRIMARY)
                              : (active ? COL_WARN_BG : COL_CYAN_SOFT),
                      COL_BORDER, active);
        if (is_auto)
            puthz(382, 379, "当前模式：自动调度", 24, 26, COL_TEXT_DARK);
        else
            puthz(382, 379, "当前模式：手动操控", 24, 26, COL_TEXT_DARK);
        prt_hz16_asc16_size(644, 384, 1, 1, "[点击切换]", COL_CYAN, "HZK\\HZK16");
    }
    else if (id == 2)
    {
        draw_pill_btn(220, 474, 520, 560,
                      active ? COL_SUCCESS : COL_SUCCESS_BG, COL_BORDER, active);
        puthz(296, 501, "入库模拟", 32, 32, COL_TEXT_DARK);
    }
    else if (id == 3)
    {
        draw_pill_btn(560, 474, 860, 560,
                      active ? COL_SKY : COL_CYAN_SOFT, COL_BORDER, active);
        puthz(636, 501, "出库模拟", 32, 32, COL_TEXT_DARK);
    }
}

static void draw_mock_buttons(int is_auto, int hov)
{
    draw_mock_btn(1, is_auto, hov == 1);
    draw_mock_btn(2, is_auto, hov == 2);
    draw_mock_btn(3, is_auto, hov == 3);
}

static void draw_mock_hub(int *robonum, int *item, int is_auto)
{
    char buf[48];
    int s0 = statistics_in[0] - statistics_out[0];
    int s1 = statistics_in[1] - statistics_out[1];
    int s2 = statistics_in[2] - statistics_out[2];

    draw_dotgrid_bg();
    draw_sidebar(5);

    draw_card(126, 18, 988, 74, 3, COL_WHITE, COL_BORDER);
    draw_pixel_sailboat_small(144, 38);
    puthz(174, 34, "仓储调度模拟中心", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(650, 38, 1, 1,
        is_auto ? "自动: 栅格规划 + 低电回充" : "手动: WASD / 方向键操控",
        COL_CYAN, "HZK\\HZK16");

    draw_card(162, 106, 920, 698, 3, COL_WHITE, COL_BORDER);

    draw_card(192, 134, 412, 294, 3, COL_BG_LIGHT, COL_BORDER);
    prt_hz16_asc16_size(214, 152, 1, 1, "启用机器人数量", COL_TEXT_SUB, "HZK\\HZK16");
    if (is_auto)
    {
        sprintf(buf, "%d", *robonum);
        put_asc16_size(282, 194, 4, 4, buf, COL_CYAN);
        prt_hz16_asc16_size(214, 264, 1, 1, "台 AGV 协同作业", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else
    {
        puthz(236, 198, "单机手控", 24, 24, COL_CYAN);
        prt_hz16_asc16_size(214, 264, 1, 1, "Space 切换 1x/2x", COL_TEXT_DARK, "HZK\\HZK16");
    }

    draw_card(434, 134, 666, 294, 3, COL_BG_LIGHT, COL_BORDER);
    prt_hz16_asc16_size(454, 152, 1, 1, "本次任务 (1/2/3类)", COL_TEXT_SUB, "HZK\\HZK16");
    sprintf(buf, "%d / %d / %d", item[0], item[1], item[2]);
    put_asc16_size(460, 198, 2, 2, buf, COL_TEXT_DARK);
    sprintf(buf, "合计: %d 件待搬运", item[0] + item[1] + item[2]);
    prt_hz16_asc16_size(454, 262, 1, 1, buf, COL_CYAN, "HZK\\HZK16");

    draw_card(688, 134, 890, 294, 3, COL_BG_LIGHT, COL_BORDER);
    prt_hz16_asc16_size(706, 152, 1, 1, "当前在库库存", COL_TEXT_SUB, "HZK\\HZK16");
    sprintf(buf, "%d / %d / %d", s0, s1, s2);
    put_asc16_size(708, 198, 2, 2, buf, COL_SUCCESS_DARK);
    prt_hz16_asc16_size(706, 262, 1, 1, "出库前请确保充足", COL_TEXT_SUB, "HZK\\HZK16");

    Line1(192, 326, 890, 326, COL_BORDER_SOFT);
    draw_mock_buttons(is_auto, 0);

    draw_toast(220, 608, 860, 662,
        is_auto ? "支持 1/2/3 实时倍速、低电自动回充演示与路径轨迹回放"
                : "手动模式支持 WASD / 方向键、Space 加速与目标货架高亮指引",
        0);
}

void draw_mock_menu(int *robonum, int *item) { draw_mock_hub(robonum, item, 1); }
void draw_hand(int *item) { int d = 1; draw_mock_hub(&d, item, 0); }

int mock_menu(int *flag, int *robonum, int *item, ROHEAD *rohp, SHHEAD *shhp)
{
    int side_hov = -1, btn_hov = 0, new_hov;
    (void)rohp;
    auto_flag = 1;

    mouse_off(&mouse);
    draw_mock_hub(robonum, item, auto_flag);
    mouse_on(mouse);
    mouse_wait_release();
    reset_shelf(shhp, item);

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(5, &side_hov);

        new_hov = 0;
        if (MouseIn(310, 356, 770, 428)) new_hov = 1;
        else if (MouseIn(220, 474, 520, 560)) new_hov = 2;
        else if (MouseIn(560, 474, 860, 560)) new_hov = 3;

        if (new_hov != btn_hov)
        {
            mouse_off(&mouse);
            if (btn_hov > 0) draw_mock_btn(btn_hov, auto_flag, 0);
            if (new_hov > 0) draw_mock_btn(new_hov, auto_flag, 1);
            mouse_on(mouse);
            btn_hov = new_hov;
        }

        if (mouse_click(310, 356, 770, 428))
        {
            auto_flag = !auto_flag;
            mouse_off(&mouse); draw_mock_hub(robonum, item, auto_flag); mouse_on(mouse);
            btn_hov = 0;
        }
        else if (mouse_click(220, 474, 520, 560))
        {
            if (auto_flag == 1 && *robonum <= 0)
            {
                mouse_off(&mouse); draw_toast(220, 608, 860, 662, "请先在 [设置人机] 中配置至少 1 台 AGV！", 2); mouse_on(mouse);
            }
            else if (item[0] == 0 && item[1] == 0 && item[2] == 0)
            {
                mouse_off(&mouse); draw_toast(220, 608, 860, 662, "请先在 [设置货物] 中配置待入库货物！", 2); mouse_on(mouse);
            }
            else { *flag = auto_flag ? 9 : 12; return 0; }
        }
        else if (mouse_click(560, 474, 860, 560))
        {
            if (auto_flag == 1 && *robonum <= 0)
            {
                mouse_off(&mouse); draw_toast(220, 608, 860, 662, "请先在 [设置人机] 中配置至少 1 台 AGV！", 2); mouse_on(mouse);
            }
            else if (item[0] == 0 && item[1] == 0 && item[2] == 0)
            {
                mouse_off(&mouse); draw_toast(220, 608, 860, 662, "请先在 [设置货物] 中配置待出库货物！", 2); mouse_on(mouse);
            }
            else if (judge_itemnum(item) == 0)
            {
                mouse_off(&mouse); draw_toast(220, 608, 860, 662, "现有库存不足，请先入库或调小出库数量！", 2); mouse_on(mouse);
            }
            else { *flag = auto_flag ? 8 : 13; return 0; }
        }

        if (mouse_click(0, 0, 100, 50))         { *flag = 3;  return 0; }
        else if (mouse_click(0, 50, 100, 136))  { *flag = 15; return 0; }
        else if (mouse_click(0, 137, 100, 223)) { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310)) { *flag = 5;  return 0; }
        else if (mouse_click(0, 311, 100, 397)) { *flag = 6;  return 0; }
        else if (mouse_click(0, 485, 100, 571)) { *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658)) { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_mock_hub(robonum, item, auto_flag); mouse_on(mouse);
            side_hov = -1; btn_hov = 0;
        }
        delay(10);
    }
}

void draw_mock_select(void) { draw_selecter(); }

void draw_selecter(void)
{
    int i, y1;
    char *labels[7];
    unsigned int bgs[7];
    labels[0] = "开始模拟";
    labels[1] = "路径预览";
    labels[2] = "显示轨迹";
    labels[3] = "慢速重演";
    labels[4] = "快速重演";
    labels[5] = "低电测试";
    labels[6] = "一键充电";
    bgs[0] = COL_PRIMARY;
    bgs[1] = COL_CYAN_SOFT;
    bgs[2] = COL_WHITE;
    bgs[3] = COL_WHITE;
    bgs[4] = COL_WHITE;
    bgs[5] = COL_DANGER_BG;
    bgs[6] = COL_SUCCESS_BG;

    bar1(924, 0, 1023, 767, COL_WHITE);
    Line1(924, 0, 924, 767, COL_BORDER);
    Line1(925, 0, 925, 767, COL_BORDER);
    prt_hz16_asc16_size(942, 14, 1, 1, "控制面板", COL_TEXT_DARK, "HZK\\HZK16");
    Line1(932, 36, 1016, 36, COL_BORDER_SOFT);

    for (i = 0; i < 7; i++)
    {
        y1 = 44 + i * 62;
        draw_ui_btn(932, y1, 1016, y1 + 52, 3, bgs[i], COL_BORDER);
        prt_hz16_asc16_size(942, y1 + 17, 1, 1, labels[i], COL_TEXT_DARK, "HZK\\HZK16");
    }

    /* 清空轨迹小按钮 */
    draw_ui_btn(932, 480, 1016, 522, 3, COL_BG_LIGHT, COL_BORDER);
    prt_hz16_asc16_size(942, 492, 1, 1, "清空画面", COL_TEXT_SUB, "HZK\\HZK16");

    /* 轨迹图例卡片 */
    bar1(932, 536, 1016, 650, COL_BG_LIGHT);
    bar2(932, 536, 1016, 650, COL_BORDER);
    prt_hz16_asc16_size(942, 544, 1, 1, "轨迹图例", COL_TEXT_DARK, "HZK\\HZK16");
    bar1(940, 572, 956, 582, COL_DANGER); put_asc16_size(962, 569, 1, 1, "AGV1", COL_TEXT_DARK);
    bar1(940, 598, 956, 608, COL_CYAN);   put_asc16_size(962, 595, 1, 1, "AGV2", COL_TEXT_DARK);
    bar1(940, 624, 956, 634, COL_SUCCESS);put_asc16_size(962, 621, 1, 1, "AGV3", COL_TEXT_DARK);

    prt_hz16_asc16_size(934, 662, 1, 1, "1/2/3倍速", COL_CYAN, "HZK\\HZK16");
    prt_hz16_asc16_size(934, 688, 1, 1, "Space暂停", COL_TEXT_SUB, "HZK\\HZK16");
    prt_hz16_asc16_size(934, 714, 1, 1, "ESC 中断", COL_DANGER, "HZK\\HZK16");
}

int judge_mock(int robonum, int *item)
{
    return !(robonum <= 0 || (item[0] == 0 && item[1] == 0 && item[2] == 0));
}

int judge_itemnum(int *item)
{
    int i;
    for (i = 0; i < 3; i++)
        if (statistics_in[i] - statistics_out[i] - item[i] < 0) return 0;
    return 1;
}

int random_num(void) { return rand() % 3; }

SHNODE *find_shelf(int type, SHHEAD *hp)
{
    SHNODE *p;
    if (hp == NULL) return NULL;
    p = hp->head;
    while (p != NULL) { if (p->shelf.type == type) return p; p = p->next; }
    return NULL;
}

void update_shelf(int type, SHHEAD *hp)
{
    int i, j, idx;
    SHNODE *p;
    if (type < 1 || type > 3 || hp == NULL) return;
    p = find_shelf(type, hp);
    if (p == NULL) return;
    for (j = 0; j < 5; j++) draw_item(p->shelf.x, p->shelf.y, -1, 0, j);
    idx = p->shelf.num;
    if (idx > 10) idx = 10;
    for (i = 0; i < 2; i++)
        for (j = 0; j < 5; j++)
        {
            if (idx <= 0) return;
            draw_item(p->shelf.x, p->shelf.y, type, i, j);
            idx--;
        }
}

void setRobotPoint(Robot *robot, int id, int pointid)
{
    Robot *head = findRobot(robot, id);
    if (head != NULL && pointid >= 0 && pointid < 12)
        setTarget(head, point[pointid].x, point[pointid].y);
    robotlist = robot;
}
