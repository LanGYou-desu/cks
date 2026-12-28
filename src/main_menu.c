#include "allfunc.h"

int statistics_in[3] = {0, 0, 0};
int statistics_out[3] = {0, 0, 0};
int timestep = 0;

static void draw_dash_action_btn(int id, int active)
{
    if (id == 1)
    {
        draw_ui_btn(638, 456, 804, 530, 3, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
        puthz(674, 480, "工单调度", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 2)
    {
        draw_ui_btn(820, 456, 988, 530, 3, active ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
        puthz(856, 480, "算法对比", 24, 24, COL_CYAN);
    }
    else if (id == 3)
    {
        draw_ui_btn(638, 546, 804, 620, 3, active ? COL_SUCCESS_BG : COL_WHITE, COL_BORDER);
        puthz(674, 570, "监控热力", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 4)
    {
        draw_ui_btn(820, 546, 988, 620, 3, active ? COL_WARN_BG : COL_WHITE, COL_BORDER);
        puthz(856, 570, "报告审计", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 5)
    {
        draw_ui_btn(638, 12, 720, 44, 3, active ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
        prt_hz16_asc16_size(652, 20, 1, 1, "? 指南", COL_TEXT_DARK, "HZK\\HZK16");
    }
}

static void draw_dash_actions(int hov)
{
    draw_dash_action_btn(1, hov == 1);
    draw_dash_action_btn(2, hov == 2);
    draw_dash_action_btn(3, hov == 3);
    draw_dash_action_btn(4, hov == 4);
}

static void draw_kpi_card(int x1, int y1, int x2, int y2, char *label, int val, unsigned int accent)
{
    char num[16];
    sprintf(num, "%d", val);
    draw_card(x1, y1, x2, y2, 3, COL_WHITE, COL_BORDER);
    bar1(x1 + 12, y1 + 12, x1 + 20, y2 - 12, accent);
    bar2(x1 + 12, y1 + 12, x1 + 20, y2 - 12, COL_BORDER);
    prt_hz16_asc16_size(x1 + 32, y1 + 14, 1, 1, label, COL_TEXT_SUB, "HZK\\HZK16");
    put_asc16_size(x1 + 32, y1 + 42, 3, 3, num, COL_TEXT_DARK);
}

void draw_main_menu(void)
{
    int s0 = wms_cat_stock(0);
    int s1 = wms_cat_stock(1);
    int s2 = wms_cat_stock(2);
    int tot = s0 + s1 + s2;
    int low_n = wms_low_stock_alerts();
    int exp_n = wms_expiring_count(15);
    int pend_n = wms_pending_orders();
    char buf[128];

    draw_dotgrid_bg();
    draw_sidebar(0);

    bar1(102, 0, 1023, 56, COL_WHITE);
    Line1(102, 56, 1023, 56, COL_BORDER);
    Line1(102, 57, 1023, 57, COL_BORDER);
    puthz(126, 16, "智能仓储总控台", 24, 24, COL_TEXT_DARK);
    bar1(126, 51, 290, 56, COL_PRIMARY);

    draw_ui_btn(638, 12, 720, 44, 3, COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(652, 20, 1, 1, "? 指南", COL_CYAN, "HZK\\HZK16");

    bar1(732, 14, 996, 44, COL_CYAN_SOFT);
    bar2(732, 14, 996, 44, COL_BORDER);
    if (login_flag == 1) sprintf(buf, "管理员: %s", current_user);
    else sprintf(buf, "当前: 游客体验模式");
    prt_hz16_asc16_size(750, 21, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

    /* 实时 WMS 告警公告栏 */
    bar1(102, 58, 1023, 94, (low_n > 0 || exp_n > 0) ? COL_WARN_BG : COL_CYAN_SOFT);
    Line1(102, 94, 1023, 94, COL_BORDER);
    draw_pixel_sailboat_small(126, 68);
    sprintf(buf, "实时看板  策略:%s | 待办工单:%d | 低库预警:%d类 | 临期(<=15天):%d件 | 存档:WMS.DAT",
            wms_policy_name(wms_policy), pend_n, low_n, exp_n);
    prt_hz16_asc16_size(156, 69, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

    /* 左侧孪生主卡 */
    draw_card(124, 114, 616, 746, 3, COL_WHITE, COL_BORDER);
    Readbmp64k(131, 118, "image\\nijika.bmp");
    Line1(131, 660, 608, 660, COL_BORDER);

    prt_hz16_asc16_size(144, 672, 1, 1, "30库位实时库容占比（红框为低于补货阈值）", COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "A类:%d/10", s0);
    prt_hz16_asc16_size(144, 698, 1, 1, buf, s0 < wms_reorder_th[0] ? COL_DANGER : COL_TEXT_SUB, "HZK\\HZK16");
    draw_progress_bar(144, 718, 134, 14, s0 * 10, s0 < wms_reorder_th[0] ? COL_DANGER : COL_CARGO1);

    sprintf(buf, "B类:%d/10", s1);
    prt_hz16_asc16_size(302, 698, 1, 1, buf, s1 < wms_reorder_th[1] ? COL_DANGER : COL_TEXT_SUB, "HZK\\HZK16");
    draw_progress_bar(302, 718, 134, 14, s1 * 10, s1 < wms_reorder_th[1] ? COL_DANGER : COL_CARGO2);

    sprintf(buf, "C类:%d/10", s2);
    prt_hz16_asc16_size(460, 698, 1, 1, buf, s2 < wms_reorder_th[2] ? COL_DANGER : COL_TEXT_SUB, "HZK\\HZK16");
    draw_progress_bar(460, 718, 134, 14, s2 * 10, s2 < wms_reorder_th[2] ? COL_DANGER : COL_CARGO3);

    /* 右侧真实业务 KPI */
    draw_kpi_card(638, 114, 988, 214, "当前在库总计 (30库位)", tot, COL_SUCCESS);
    draw_kpi_card(638, 228, 988, 328, "待调度工单队列 (单)", pend_n, COL_PRIMARY);
    draw_kpi_card(638, 342, 988, 442, "异常预警 (低库+临期)", low_n + exp_n, COL_DANGER);

    draw_dash_actions(0);

    /* 底部效能遥测卡 */
    draw_card(638, 636, 988, 746, 3, COL_WHITE, COL_BORDER);
    bar1(640, 638, 986, 668, COL_CYAN_SOFT);
    Line1(638, 668, 988, 668, COL_BORDER);
    prt_hz16_asc16_size(654, 646, 1, 1, "调度效能与持久化状态", COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "里程: %ld m    回充: %d 次", sim_total_dist / 20L, sim_charge_events);
    prt_hz16_asc16_size(654, 682, 1, 1, buf, COL_CYAN, "HZK\\HZK16");
    sprintf(buf, "步数: %ld 步   审计: %d 条", sim_total_steps, wms_audit_cnt);
    prt_hz16_asc16_size(654, 712, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
}

int main_menu(int *flag, int *robonum, int *item)
{
    int btn_hov = 0, new_btn, side_hov = -1;
    (void)robonum; (void)item;

    mouse_off(&mouse);
    draw_main_menu();
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(0, &side_hov);

        new_btn = 0;
        if (MouseIn(638, 456, 804, 530)) new_btn = 1;
        else if (MouseIn(820, 456, 988, 530)) new_btn = 2;
        else if (MouseIn(638, 546, 804, 620)) new_btn = 3;
        else if (MouseIn(820, 546, 988, 620)) new_btn = 4;
        else if (MouseIn(638, 12, 720, 44)) new_btn = 5;

        if (new_btn != btn_hov)
        {
            mouse_off(&mouse);
            if (btn_hov > 0) draw_dash_action_btn(btn_hov, 0);
            if (new_btn > 0) draw_dash_action_btn(new_btn, 1);
            mouse_on(mouse);
            btn_hov = new_btn;
        }

        if (mouse_click(638, 12, 720, 44))       { *flag = 11; return 0; }
        else if (mouse_click(0, 0, 100, 49))
        {
            if (confirm_dialog(0)) { wms_save(); *flag = 0; return 0; }
            mouse_off(&mouse); draw_main_menu(); mouse_on(mouse); side_hov = -1; btn_hov = 0;
        }
        else if (mouse_click(0, 50, 100, 136))   { *flag = 15; return 0; }
        else if (mouse_click(0, 137, 100, 223))  { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310))  { *flag = 5;  return 0; }
        else if (mouse_click(0, 311, 100, 397))  { *flag = 6;  return 0; }
        else if (mouse_click(0, 398, 100, 484))  { *flag = 7;  return 0; }
        else if (mouse_click(0, 485, 100, 571))  { *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658))  { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_main_menu(); mouse_on(mouse); side_hov = -1; btn_hov = 0;
        }
        else if (mouse_click(638, 456, 804, 530)) { *flag = 15; return 0; }
        else if (mouse_click(820, 456, 988, 530)) { *flag = 16; return 0; }
        else if (mouse_click(638, 546, 804, 620)) { *flag = 6;  return 0; }
        else if (mouse_click(820, 546, 988, 620)) { *flag = 14; return 0; }
        delay(10);
    }
}
