#include "allfunc.h"

static int g_env_temp = 22;
static int g_env_hum  = 45;
static int g_env_init = 0;
static int g_mon_mode = 0; /* 0=库存视图 1=通行热力图 2=效期预警视图 */

static void draw_mode_tab(int idx, int active, int hov)
{
    int x1 = 386 + idx * 88;
    const char *lbl[3] = {"库存视图", "热力分布", "效期预警"};
    unsigned int bg = active ? COL_PRIMARY : (hov ? COL_CYAN_SOFT : COL_WHITE);
    draw_ui_btn(x1, 124, x1 + 82, 158, 3, bg, COL_BORDER);
    prt_hz16_asc16_size(x1 + 12, 133, 1, 1, (char *)lbl[idx], COL_TEXT_DARK, "HZK\\HZK16");
}

static void draw_heat_clear_btn(int hov)
{
    if (g_mon_mode != 1) return;
    draw_ui_btn(474, 166, 556, 196, 2, hov ? COL_DANGER_HOV : COL_DANGER_BG, COL_BORDER);
    prt_hz16_asc16_size(486, 173, 1, 1, "清空热力", COL_TEXT_DARK, "HZK\\HZK16");
}

static void draw_mode_tabs(int mode)
{
    draw_mode_tab(0, mode == 0, 0);
    draw_mode_tab(1, mode == 1, 0);
    draw_mode_tab(2, mode == 2, 0);
    draw_heat_clear_btn(0);
}

static void draw_heatmap_overlay(void)
{
    int gx, gy;
    unsigned int mx = wms_heat_max();
    if (mx == 0)
    {
        draw_toast(280, 340, 740, 394, "暂无通行数据，请先执行一次工单或模拟！", 3);
        return;
    }
    for (gy = 0; gy < HEAT_H; gy++)
    {
        for (gx = 0; gx < HEAT_W; gx++)
        {
            unsigned int v = wms_heat[gy][gx];
            int px = gx * 16, py = gy * 16;
            unsigned int c;
            if (v == 0 || px < 110 || px > 910) continue;
            if (v * 4 >= mx * 3)      c = COL_DANGER;
            else if (v * 2 >= mx)     c = COL_PRIMARY;
            else if (v * 4 >= mx)     c = COL_SKY;
            else                      c = COL_CYAN_SOFT;
            bar1(px + 1, py + 1, px + 14, py + 14, c);
        }
    }
}

static void draw_bin_layer(int mode)
{
    int c, b, f;
    for (c = 0; c < 3; c++)
    {
        for (b = 0; b < 5; b++)
        {
            /* 若有二层优先展示二层，否则底层 */
            WMSBin *bn = &wms_bins[c][0][b];
            int has_f1 = wms_bins[c][1][b].occupied;
            int rx = shelfpoint[c].x;
            int ry = shelfpoint[c].y + IL * b;
            unsigned int fill;
            char tag[8];

            if (!bn->occupied && !has_f1)
            {
                draw_item(shelfpoint[c].x, shelfpoint[c].y, -1, 0, b);
                continue;
            }

            if (mode == 2)
            {
                int min_life = bn->occupied ? bn->shelf_life : 999;
                if (has_f1 && wms_bins[c][1][b].shelf_life < min_life)
                    min_life = wms_bins[c][1][b].shelf_life;
                fill = (min_life <= 15) ? COL_DANGER : (min_life <= 30 ? COL_PRIMARY : COL_SUCCESS);
                bar1(rx - 28, ry - 28, rx + 28, ry + 28, fill);
                bar2(rx - 28, ry - 28, rx + 28, ry + 28, COL_BORDER);
                sprintf(tag, "%dd", min_life);
                put_asc16_size(rx - 14, ry - 8, 1, 1, tag, COL_TEXT_DARK);
            }
            else
            {
                if (bn->occupied) draw_item(shelfpoint[c].x, shelfpoint[c].y, c + 1, 0, b);
                if (has_f1) draw_item(shelfpoint[c].x, shelfpoint[c].y, c + 1, 1, b);
            }
        }
    }
}

static void draw_inspector_card(int mode, int cat_or_id, int bay, ROHEAD *rohp)
{
    int x1 = 114, y1 = 12, x2 = 374, y2 = 172;
    char buf[128];
    RONODE *p;
    int bat = 0;
    unsigned int bar_col;

    draw_card(x1, y1, x2, y2, 3, COL_WHITE, COL_BORDER);
    bar1(x1 + 2, y1 + 2, x2 - 2, y1 + 34, COL_CYAN_SOFT);
    Line1(x1, y1 + 34, x2, y1 + 34, COL_BORDER);

    if (mode == 0)
    {
        prt_hz16_asc16_size(x1 + 14, y1 + 10, 1, 1, "30库位 & AGV 实时检测", COL_TEXT_DARK, "HZK\\HZK16");
        prt_hz16_asc16_size(x1 + 14, y1 + 52, 1, 1, "悬停任一货架格查看：", COL_TEXT_DARK, "HZK\\HZK16");
        prt_hz16_asc16_size(x1 + 14, y1 + 80, 1, 1, "库位码 / SKU / 批次", COL_TEXT_SUB, "HZK\\HZK16");
        prt_hz16_asc16_size(x1 + 14, y1 + 108, 1, 1, "单箱重量 / 剩余保质期", COL_TEXT_SUB, "HZK\\HZK16");
        prt_hz16_asc16_size(x1 + 14, y1 + 136, 1, 1, "悬停左下 AGV 查电量", COL_CYAN, "HZK\\HZK16");
    }
    else if (mode == 1)
    {
        sprintf(buf, "AGV-%d 状态监测", cat_or_id);
        prt_hz16_asc16_size(x1 + 14, y1 + 10, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
        p = (rohp != NULL) ? rohp->head : NULL;
        while (p != NULL) { if (p->robot.id == cat_or_id) { bat = (int)p->robot.energy; break; } p = p->next; }
        bar_col = (bat < 30) ? COL_DANGER : (bat < 60 ? COL_PRIMARY : COL_SUCCESS);
        sprintf(buf, "剩余电量: %d%%", bat);
        prt_hz16_asc16_size(x1 + 14, y1 + 54, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
        draw_progress_bar(x1 + 14, y1 + 86, 232, 18, bat, bar_col);
        prt_hz16_asc16_size(x1 + 14, y1 + 124, 1, 1,
            bat < 30 ? "提示: 低电量建议回充" : "状态: 电量充足待命中",
            bat < 30 ? COL_DANGER : COL_SUCCESS_DARK, "HZK\\HZK16");
    }
    else if (mode == 2)
    {
        WMSBin *bn = &wms_bins[cat_or_id][0][bay];
        WMSBin *bn2 = &wms_bins[cat_or_id][1][bay];
        sprintf(buf, "库位 %s 详情", bn->code);
        prt_hz16_asc16_size(x1 + 14, y1 + 10, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
        if (!bn->occupied && !bn2->occupied)
        {
            prt_hz16_asc16_size(x1 + 14, y1 + 66, 1, 1, "当前库位: 空闲可用", COL_SUCCESS_DARK, "HZK\\HZK16");
            prt_hz16_asc16_size(x1 + 14, y1 + 98, 1, 1, "可用于新批次入库上架", COL_TEXT_SUB, "HZK\\HZK16");
        }
        else
        {
            WMSBin *show = bn->occupied ? bn : bn2;
            sprintf(buf, "SKU:%s  重:%dkg", show->sku, show->weight_kg);
            prt_hz16_asc16_size(x1 + 14, y1 + 50, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
            sprintf(buf, "批次: %s", show->batch);
            prt_hz16_asc16_size(x1 + 14, y1 + 78, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
            sprintf(buf, "效期: %d 天  二层:%s", show->shelf_life, bn2->occupied ? "有" : "无");
            prt_hz16_asc16_size(x1 + 14, y1 + 106, 1, 1, buf,
                                show->shelf_life <= 15 ? COL_DANGER : COL_CYAN, "HZK\\HZK16");
            sprintf(buf, "货类库存: %d/10 预警:<%d", wms_cat_stock(cat_or_id), wms_reorder_th[cat_or_id]);
            prt_hz16_asc16_size(x1 + 14, y1 + 136, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
        }
    }
}

static void draw_robots_bar(ROHEAD *rohp, int highlight_id)
{
    int count = 1, rx;
    RONODE *p;
    if (rohp == NULL) return;
    p = rohp->head;
    while (p != NULL && count <= 3)
    {
        rx = (count == 1) ? 307 : (count == 2 ? 243 : 179);
        bar2(rx - 28, 710 - 28, rx + 28, 710 + 28, (highlight_id == count) ? COL_PRIMARY : COL_BG_CANVAS);
        bar2(rx - 27, 710 - 27, rx + 27, 710 + 27, (highlight_id == count) ? COL_BORDER : COL_BG_CANVAS);
        draw_robot_ex(rx, 710, 0, p->robot.id, (int)p->robot.energy, 0);
        count++; p = p->next;
    }
}

static void draw_charge_btn(int hover, int enabled)
{
    if (!enabled) return;
    draw_ui_btn(684, 672, 996, 738, 3, hover ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
    puthz(762, 692, "一键全员充电", 24, 26, COL_TEXT_DARK);
}

void draw_energy_monitor(ROHEAD *rohp)
{
    char buf[128];
    if (!g_env_init) { g_env_temp = 21 + (rand() % 4); g_env_hum = 42 + (rand() % 8); g_env_init = 1; }

    bar1(0, 0, 1023, 767, COL_BG_CANVAS);
    draw_warehouse_map(g_mon_mode == 1 ? 0 : 1, 0);
    bar1(924, 0, 1023, 767, COL_BG_CANVAS);
    draw_sidebar(4);

    if (g_mon_mode == 1) draw_heatmap_overlay();
    else draw_bin_layer(g_mon_mode);

    draw_mode_tabs(g_mon_mode);

    /* 右上环境与预警总览卡 */
    draw_card(684, 12, 996, 134, 3, COL_WHITE, COL_BORDER);
    bar1(686, 14, 994, 44, COL_CYAN_SOFT);
    Line1(684, 44, 996, 44, COL_BORDER);
    prt_hz16_asc16_size(700, 21, 1, 1, "仓库环境与库存预警", COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "温度:%dC  湿度:%d%%", g_env_temp, g_env_hum);
    prt_hz16_asc16_size(700, 58, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "低库预警:%d类  临期:%d件", wms_low_stock_alerts(), wms_expiring_count(15));
    prt_hz16_asc16_size(700, 90, 1, 1, buf,
                        (wms_low_stock_alerts() > 0 || wms_expiring_count(15) > 0) ? COL_DANGER : COL_SUCCESS_DARK,
                        "HZK\\HZK16");

    draw_inspector_card(0, 0, 0, rohp);
    prt_hz16_asc16_size(148, 656, 1, 1, "AGV 停泊监控区 (悬停查电)", COL_TEXT_SUB, "HZK\\HZK16");
    draw_robots_bar(rohp, 0);
    draw_charge_btn(0, (rohp != NULL && rohp->length > 0));
}

int energy_monitor(int *flag, ROHEAD *rohp)
{
    int side_hov = -1, cur_mode = 0, cur_id = -1, cur_bay = -1;
    int new_mode, new_id, new_bay, chg_hov = 0, new_chg, tab_hov = -1, new_tab;
    int hclr_hov = 0, new_hclr, step, c, b;
    RONODE *p;

    mouse_off(&mouse);
    draw_energy_monitor(rohp);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(4, &side_hov);

        /* 三视图标签悬停局部刷新 */
        new_tab = -1;
        if (MouseIn(386, 124, 468, 158)) new_tab = 0;
        else if (MouseIn(474, 124, 556, 158)) new_tab = 1;
        else if (MouseIn(562, 124, 644, 158)) new_tab = 2;
        if (new_tab != tab_hov)
        {
            mouse_off(&mouse);
            if (tab_hov >= 0) draw_mode_tab(tab_hov, g_mon_mode == tab_hov, 0);
            if (new_tab >= 0) draw_mode_tab(new_tab, g_mon_mode == new_tab, 1);
            mouse_on(mouse);
            tab_hov = new_tab;
        }

        new_hclr = (g_mon_mode == 1 && MouseIn(474, 166, 556, 196));
        if (new_hclr != hclr_hov)
        {
            mouse_off(&mouse); draw_heat_clear_btn(new_hclr); mouse_on(mouse);
            hclr_hov = new_hclr;
        }

        /* 三视图切换标签 */
        if (mouse_click(386, 124, 468, 158)) { g_mon_mode = 0; tab_hov = -1; hclr_hov = 0; mouse_off(&mouse); draw_energy_monitor(rohp); mouse_on(mouse); cur_mode = -1; }
        else if (mouse_click(474, 124, 556, 158)) { g_mon_mode = 1; tab_hov = -1; hclr_hov = 0; mouse_off(&mouse); draw_energy_monitor(rohp); mouse_on(mouse); cur_mode = -1; }
        else if (mouse_click(562, 124, 644, 158)) { g_mon_mode = 2; tab_hov = -1; hclr_hov = 0; mouse_off(&mouse); draw_energy_monitor(rohp); mouse_on(mouse); cur_mode = -1; }
        else if (g_mon_mode == 1 && mouse_click(474, 166, 556, 196))
        {
            wms_heat_clear();
            wms_save();
            wms_log("HEAT", "管理员已清空通道热力分布统计");
            mouse_off(&mouse);
            draw_energy_monitor(rohp);
            draw_toast(684, 622, 996, 660, "通行热力图已清空！", 1);
            mouse_on(mouse);
            cur_mode = -1;
        }

        /* 点击货架格：空闲位快捷补货入库 / 临期位优先出库 */
        if (g_mon_mode != 1 && cur_mode == 2 && (mouse.key & 1))
        {
            WMSBin *b1 = &wms_bins[cur_id][0][cur_bay];
            WMSBin *b2 = &wms_bins[cur_id][1][cur_bay];
            mouse_wait_release();
            if (!b1->occupied && !b2->occupied)
            {
                wms_add_order(ORD_IN, cur_id, 1, PRIO_NORM, "监控点击补货");
                mouse_off(&mouse);
                draw_toast(684, 622, 996, 660, "已为空位生成 1 件补货工单！", 1);
                mouse_on(mouse);
            }
            else if ((b1->occupied && b1->shelf_life <= 15) || (b2->occupied && b2->shelf_life <= 15))
            {
                wms_add_order(ORD_OUT, cur_id, 1, PRIO_HIGH, "临期优先出库");
                mouse_off(&mouse);
                draw_toast(684, 622, 996, 660, "已为临期货位生成优先出库单！", 3);
                mouse_on(mouse);
            }
        }

        new_mode = 0; new_id = 0; new_bay = 0;
        if (rohp != NULL)
        {
            if (rohp->length >= 1 && MouseIn(282, 685, 332, 735)) { new_mode = 1; new_id = 1; }
            else if (rohp->length >= 2 && MouseIn(218, 685, 268, 735)) { new_mode = 1; new_id = 2; }
            else if (rohp->length >= 3 && MouseIn(154, 685, 204, 735)) { new_mode = 1; new_id = 3; }
        }
        if (new_mode == 0)
        {
            for (c = 0; c < 3; c++)
            {
                if (mouse.x >= obs[c + 1].x1 && mouse.x <= obs[c + 1].x2 &&
                    mouse.y >= obs[c + 1].y1 && mouse.y <= obs[c + 1].y2)
                {
                    b = (mouse.y - obs[c + 1].y1) / IL;
                    if (b < 0) b = 0; if (b > 4) b = 4;
                    new_mode = 2; new_id = c; new_bay = b;
                    break;
                }
            }
        }

        if (new_mode != cur_mode || new_id != cur_id || new_bay != cur_bay)
        {
            mouse_off(&mouse);
            draw_inspector_card(new_mode, new_id, new_bay, rohp);
            draw_robots_bar(rohp, new_mode == 1 ? new_id : 0);
            mouse_on(mouse);
            cur_mode = new_mode; cur_id = new_id; cur_bay = new_bay;
        }

        new_chg = (rohp != NULL && rohp->length > 0 && MouseIn(684, 672, 996, 738));
        if (new_chg != chg_hov)
        {
            mouse_off(&mouse); draw_charge_btn(new_chg, 1); mouse_on(mouse);
            chg_hov = new_chg;
        }

        if (rohp != NULL && rohp->length > 0 && mouse_click(684, 672, 996, 738))
        {
            mouse_off(&mouse);
            for (step = 0; step < 6; step++)
            {
                p = rohp->head;
                while (p != NULL) { p->robot.energy += 20.0f; if (p->robot.energy > 100.0f) p->robot.energy = 100.0f; p = p->next; }
                draw_robots_bar(rohp, 0);
                delay(35);
            }
            charge(rohp); wms_log("CHG", "管理员执行一键全员充电");
            draw_robots_bar(rohp, 0);
            draw_toast(684, 622, 996, 660, "全部 AGV 已充满至 100%！", 1);
            if (cur_mode == 1) draw_inspector_card(1, cur_id, 0, rohp);
            mouse_on(mouse);
        }

        if (mouse_click(0, 0, 100, 49))          { *flag = 3;  return 0; }
        else if (mouse_click(0, 50, 100, 136))   { *flag = 15; return 0; }
        else if (mouse_click(0, 137, 100, 223))  { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310))  { *flag = 5;  return 0; }
        else if (mouse_click(0, 398, 100, 484))  { *flag = 7;  return 0; }
        else if (mouse_click(0, 485, 100, 571))  { *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658))  { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_energy_monitor(rohp); mouse_on(mouse);
            side_hov = -1;
        }
        delay(10);
    }
}

void draw_none_robot(void) { bar1(0,0,1023,767,COL_BG_LIGHT); }
void charge(ROHEAD *rohp) { RONODE *p; if (!rohp) return; p = rohp->head; while (p) { p->robot.energy = 100.0f; p = p->next; } }
void show_energy(int x, int y, ROHEAD *rohp, int type) { (void)x;(void)y;(void)rohp;(void)type; }
void show_item(int x, int y, int type) { (void)x;(void)y;(void)type; }
