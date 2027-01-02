#include "allfunc.h"

void draw_anime(void)
{
    int p;
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    draw_card(240, 290, 784, 460, 3, COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(378, 326, 1, 1, "正在汇总 30 库位台账与操作审计日志...", COL_TEXT_DARK, "HZK\\HZK16");
    for (p = 20; p <= 100; p += 20)
    {
        if (kbhit()) { getch(); return; }
        draw_progress_bar(290, 378, 444, 18, p, COL_PRIMARY);
        delay(25);
    }
}

static void draw_report_btn(int id, int active)
{
    if (id == 1)
    {
        draw_ui_btn(16, 11, 112, 53, 3, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
        puthz(40, 19, "返回", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 2)
    {
        draw_ui_btn(864, 11, 1006, 53, 3, active ? COL_SUCCESS : COL_SUCCESS_BG, COL_BORDER);
        prt_hz16_asc16_size(882, 24, 1, 1, "导出 TXT 报告", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 3)
    {
        draw_ui_btn(14, 340, 54, 410, 3, active ? COL_PRIMARY_HOV : COL_WHITE, COL_BORDER);
        put_asc16_size(24, 358, 3, 3, "<", COL_TEXT_DARK);
    }
    else if (id == 4)
    {
        draw_ui_btn(970, 340, 1010, 410, 3, active ? COL_PRIMARY_HOV : COL_WHITE, COL_BORDER);
        put_asc16_size(980, 358, 3, 3, ">", COL_TEXT_DARK);
    }
    else if (id == 5)
    {
        draw_ui_btn(540, 11, 690, 53, 3, active ? COL_SKY : COL_CYAN_SOFT, COL_BORDER);
        prt_hz16_asc16_size(556, 24, 1, 1, "导出库存 CSV", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 6)
    {
        draw_ui_btn(702, 11, 852, 53, 3, active ? COL_PRIMARY_HOV : COL_WARN_BG, COL_BORDER);
        prt_hz16_asc16_size(718, 24, 1, 1, "导出审计 CSV", COL_TEXT_DARK, "HZK\\HZK16");
    }
}

static void draw_report_topbar(int choose, int hov)
{
    char title[48];
    bar1(0, 0, 1023, 64, COL_WHITE);
    Line1(0, 64, 1023, 64, COL_BORDER);
    Line1(0, 65, 1023, 65, COL_BORDER);

    draw_report_btn(1, hov == 1);
    sprintf(title, "报告与审计中心  [审计第 %d/3 页]", choose);
    prt_hz16_asc16_size(134, 24, 1, 1, title, COL_TEXT_DARK, "HZK\\HZK16");
    draw_report_btn(5, hov == 5);
    draw_report_btn(6, hov == 6);
    draw_report_btn(2, hov == 2);
    draw_report_btn(3, hov == 3);
    draw_report_btn(4, hov == 4);
}

void draw_report(void)
{
    draw_card(68, 84, 488, 434, 3, COL_WHITE, COL_BORDER);
    draw_card(508, 84, 956, 434, 3, COL_WHITE, COL_BORDER);
    draw_card(68, 454, 956, 744, 3, COL_WHITE, COL_BORDER);
}

static void draw_stock_th_card(void)
{
    int i, stock;
    char buf[128];
    unsigned int scols[3];
    const char *snames[3] = {"A类(一类)", "B类(二类)", "C类(三类)"};
    scols[0] = COL_CARGO1; scols[1] = COL_CARGO2; scols[2] = COL_CARGO3;

    bar1(70, 130, 486, 432, COL_WHITE);
    for (i = 0; i < 3; i++)
    {
        int ry = 144 + i * 80;
        stock = wms_cat_stock(i);
        draw_card(88, ry, 468, ry + 64, 3, COL_BG_LIGHT, COL_BORDER);
        bar1(90, ry + 6, 98, ry + 58, scols[i]);
        sprintf(buf, "%s: %d/10  阈值<%d", snames[i], stock, wms_reorder_th[i]);
        prt_hz16_asc16_size(110, ry + 10, 1, 1, buf,
                            stock < wms_reorder_th[i] ? COL_DANGER : COL_TEXT_DARK, "HZK\\HZK16");
        /* 阈值 - / + 实时微调按钮 */
        draw_ui_btn(392, ry + 6, 422, ry + 30, 2, wms_reorder_th[i] > 1 ? COL_WHITE : COL_BG_CANVAS, COL_BORDER);
        put_asc16_size(402, ry + 10, 1, 1, "-", COL_TEXT_DARK);
        draw_ui_btn(430, ry + 6, 460, ry + 30, 2, wms_reorder_th[i] < 8 ? COL_WHITE : COL_BG_CANVAS, COL_BORDER);
        put_asc16_size(440, ry + 10, 1, 1, "+", COL_TEXT_DARK);

        draw_progress_bar(110, ry + 38, 348, 14, stock * 10,
                          stock < wms_reorder_th[i] ? COL_DANGER : scols[i]);
    }
    sprintf(buf, "临期(<=15天): %d 件  |  策略: %s",
            wms_expiring_count(15), wms_policy_name(wms_policy));
    prt_hz16_asc16_size(92, 398, 1, 1, buf, COL_CYAN, "HZK\\HZK16");
}

static void draw_audit_card(int page)
{
    int i, offset, idx, shown = 0, per_page = 8;
    char buf[128];

    if (page < 1) page = 1;
    if (page > 3) page = 3;

    bar1(70, 456, 954, 496, COL_CYAN_SOFT);
    Line1(68, 496, 956, 496, COL_BORDER);
    sprintf(buf, "全链路操作审计日志（共 %d 条 · 第 %d/3 页 · 按时间倒序 · 左右箭头翻页）",
            wms_audit_cnt, page);
    prt_hz16_asc16_size(86, 468, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

    bar1(70, 498, 954, 742, COL_WHITE);
    offset = (page - 1) * per_page;
    if (wms_audit_cnt == 0 || offset >= wms_audit_cnt)
    {
        prt_hz16_asc16_size(340, 600, 1, 1, "本页暂无更多审计记录", COL_TEXT_SUB, "HZK\\HZK16");
        return;
    }

    for (i = 0; i < per_page && (offset + i) < wms_audit_cnt; i++)
    {
        int back = offset + i + 1;
        idx = (wms_audit_head + AUDIT_MAX - back) % AUDIT_MAX;
        prt_hz16_asc16_size(86, 512 + i * 27, 1, 1, wms_audit[idx],
                            (i % 2 == 0) ? COL_TEXT_DARK : COL_TEXT_SUB, "HZK\\HZK16");
        shown++;
    }
    (void)shown;
}

void fill_blank(int choose)
{
    char buf[128];

    /* 左上：实时库存与可调补货阈值 */
    bar1(70, 86, 486, 128, COL_CYAN_SOFT);
    Line1(68, 128, 488, 128, COL_BORDER);
    prt_hz16_asc16_size(86, 99, 1, 1, "30库位实时库存与阈值调节 (-/+)", COL_TEXT_DARK, "HZK\\HZK16");
    draw_stock_th_card();

    /* 右上：调度效能汇总 */
    bar1(510, 86, 954, 128, COL_WARN_BG);
    Line1(508, 128, 956, 128, COL_BORDER);
    prt_hz16_asc16_size(526, 99, 1, 1, "AGV 调度效能与工单统计", COL_TEXT_DARK, "HZK\\HZK16");

    sprintf(buf, "当前总库存:   %d / 30 库位", wms_total_stock());
    prt_hz16_asc16_size(530, 154, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "待办工单数:   %d 条", wms_pending_orders());
    prt_hz16_asc16_size(530, 192, 1, 1, buf, COL_CYAN, "HZK\\HZK16");
    sprintf(buf, "累计行驶里程: %ld m", sim_total_dist / 20L);
    prt_hz16_asc16_size(530, 230, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    sprintf(buf, "累计仿真步数: %ld 步", sim_total_steps);
    prt_hz16_asc16_size(530, 268, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
    sprintf(buf, "自动回充触发: %d 次", sim_charge_events);
    prt_hz16_asc16_size(530, 306, 1, 1, buf, COL_SUCCESS_DARK, "HZK\\HZK16");
    sprintf(buf, "当前操作账号: %s", current_user);
    prt_hz16_asc16_size(530, 344, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
    sprintf(buf, "导出路径: report\\STOCK.CSV | AUDIT.CSV");
    prt_hz16_asc16_size(530, 392, 1, 1, buf, COL_CYAN, "HZK\\HZK16");

    /* 下半部：真实分页审计日志 */
    draw_audit_card(choose);
}

void draw_report_menu(int choose)
{
    draw_dotgrid_bg();
    draw_report_topbar(choose, 0);
    draw_report();
    fill_blank(choose);
}

int report_menu(int *flag)
{
    int hov = 0, new_hov, key, i;
    int choose = 1;
    char thmsg[64];

    mouse_off(&mouse);
    draw_report_menu(choose);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        new_hov = 0;
        if (MouseIn(16, 11, 112, 53)) new_hov = 1;
        else if (MouseIn(540, 11, 690, 53)) new_hov = 5;
        else if (MouseIn(702, 11, 852, 53)) new_hov = 6;
        else if (MouseIn(864, 11, 1006, 53)) new_hov = 2;
        else if (MouseIn(14, 340, 54, 410)) new_hov = 3;
        else if (MouseIn(970, 340, 1010, 410)) new_hov = 4;

        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov > 0) draw_report_btn(hov, 0);
            if (new_hov > 0) draw_report_btn(new_hov, 1);
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(16, 11, 112, 53)) { *flag = 3; return 0; }
        else if (mouse_click(540, 11, 690, 53))
        {
            wms_export_stock_csv();
            mouse_off(&mouse); draw_report_menu(choose);
            draw_toast(260, 682, 764, 728, "30 库位台账已导出至 report\\STOCK.CSV！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(702, 11, 852, 53))
        {
            wms_export_audit_csv();
            mouse_off(&mouse); draw_report_menu(choose);
            draw_toast(260, 682, 764, 728, "审计日志已导出至 report\\AUDIT.CSV！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(864, 11, 1006, 53))
        {
            download_report();
            mouse_off(&mouse); draw_report_menu(choose);
            draw_toast(260, 682, 764, 728, "综合报告已导出至 report\\REPORT.TXT！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(14, 340, 54, 410))
        {
            choose = (choose == 1) ? 3 : choose - 1;
            mouse_off(&mouse); draw_report_topbar(choose, hov); draw_audit_card(choose); mouse_on(mouse);
        }
        else if (mouse_click(970, 340, 1010, 410))
        {
            choose = (choose == 3) ? 1 : choose + 1;
            mouse_off(&mouse); draw_report_topbar(choose, hov); draw_audit_card(choose); mouse_on(mouse);
        }
        else
        {
            for (i = 0; i < 3; i++)
            {
                int ry = 144 + i * 80;
                if (mouse_click(392, ry + 6, 422, ry + 30) && wms_reorder_th[i] > 1)
                {
                    wms_reorder_th[i]--;
                    wms_save();
                    sprintf(thmsg, "%c类补货阈值调整为 <%d", 'A' + i, wms_reorder_th[i]);
                    wms_log("TH", thmsg);
                    mouse_off(&mouse); draw_stock_th_card(); draw_audit_card(choose); mouse_on(mouse);
                }
                else if (mouse_click(430, ry + 6, 460, ry + 30) && wms_reorder_th[i] < 8)
                {
                    wms_reorder_th[i]++;
                    wms_save();
                    sprintf(thmsg, "%c类补货阈值调整为 <%d", 'A' + i, wms_reorder_th[i]);
                    wms_log("TH", thmsg);
                    mouse_off(&mouse); draw_stock_th_card(); draw_audit_card(choose); mouse_on(mouse);
                }
            }
        }
        if (kbhit())
        {
            key = getch();
            if (key == 0x1B) { *flag = 3; return 0; }
            else if (key == 'a' || key == 'A' || key == 75)
            {
                choose = (choose == 1) ? 3 : choose - 1;
                mouse_off(&mouse); draw_report_topbar(choose, hov); draw_audit_card(choose); mouse_on(mouse);
            }
            else if (key == 'd' || key == 'D' || key == 77)
            {
                choose = (choose == 3) ? 1 : choose + 1;
                mouse_off(&mouse); draw_report_topbar(choose, hov); draw_audit_card(choose); mouse_on(mouse);
            }
        }
        delay(10);
    }
}

void update_report(int robonum, int *item, Robot *robot, int type, int is_auto)
{
    int i, slot;
    FILE *fp;
    Robot *r = robot;
    char reportfile[3][24] = {"report\\report1.txt", "report\\report2.txt", "report\\report3.txt"};
    slot = (timestep >= 1 && timestep <= 3) ? (timestep - 1) : 0;
    fp = fopen(reportfile[slot], "w");
    if (fp == NULL) return;
    fprintf(fp, "%d\n%d\n%d\n%d,%d,%d\n", is_auto, type, robonum, item[0], item[1], item[2]);
    if (is_auto == 1)
        for (i = 0; i < robonum; i++)
        {
            fprintf(fp, "%d\n", r != NULL ? (int)r->battery : 100);
            if (r != NULL) r = r->next;
        }
    fclose(fp);
}

void download_report(void)
{
    FILE *fp = fopen("report\\report.txt", "w");
    if (fp == NULL) return;
    fprintf(fp, "========================================\n");
    fprintf(fp, "   CKS WMS v4.0 智能仓储运行综合报告\n");
    fprintf(fp, "========================================\n");
    fprintf(fp, "操作账号：%s\n", current_user);
    fprintf(fp, "调度策略：%s\n", wms_policy_name(wms_policy));
    fprintf(fp, "在库总计：%d / 30 库位 (A:%d B:%d C:%d)\n",
            wms_total_stock(), wms_cat_stock(0), wms_cat_stock(1), wms_cat_stock(2));
    fprintf(fp, "低库预警：%d 类   临期(<=15天)：%d 件\n",
            wms_low_stock_alerts(), wms_expiring_count(15));
    fprintf(fp, "待办工单：%d 条\n", wms_pending_orders());
    fprintf(fp, "累计里程：%ld m  |  步数：%ld  |  回充：%d 次\n",
            sim_total_dist / 20L, sim_total_steps, sim_charge_events);
    fprintf(fp, "========================================\n");
    fclose(fp);
    wms_log("TXT", "导出综合报告 REPORT.TXT");
}
