#include "allfunc.h"

static void collect_visible_orders(int *list, int *cnt)
{
    int i;
    *cnt = 0;
    for (i = 0; i < MAX_ORDERS && *cnt < 10; i++)
    {
        if (wms_orders[i].active)
        {
            list[*cnt] = i;
            (*cnt)++;
        }
    }
}

static void draw_order_action_btn(int id, int active)
{
    char buf[48];
    if (id == 1)
    {
        draw_ui_btn(776, 382, 990, 424, 3, active ? COL_SUCCESS : COL_SUCCESS_BG, COL_BORDER);
        prt_hz16_asc16_size(816, 395, 1, 1, "+ 新增入库工单", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 2)
    {
        draw_ui_btn(776, 434, 990, 476, 3, active ? COL_DANGER_HOV : COL_DANGER_BG, COL_BORDER);
        prt_hz16_asc16_size(816, 447, 1, 1, "+ 紧急出库工单", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 3)
    {
        draw_ui_btn(776, 486, 990, 528, 3, active ? COL_SKY : COL_CYAN_SOFT, COL_BORDER);
        prt_hz16_asc16_size(816, 499, 1, 1, "+ 一键智能补货", COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 4)
    {
        draw_ui_btn(776, 650, 990, 728, 3, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
        puthz(808, 668, "执行待办工单", 24, 24, COL_TEXT_DARK);
        sprintf(buf, "当前共 %d 条待调度", wms_pending_orders());
        prt_hz16_asc16_size(814, 702, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    }
    else if (id == 5)
    {
        draw_ui_btn(776, 538, 878, 578, 3, active ? COL_DANGER_BG : COL_WHITE, COL_BORDER);
        prt_hz16_asc16_size(792, 550, 1, 1, "删除选中", COL_DANGER, "HZK\\HZK16");
    }
    else if (id == 6)
    {
        draw_ui_btn(888, 538, 990, 578, 3, active ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
        prt_hz16_asc16_size(904, 550, 1, 1, "清理完成", COL_TEXT_SUB, "HZK\\HZK16");
    }
    else if (id == 7)
    {
        draw_ui_btn(776, 590, 990, 632, 3, active ? COL_CYAN_SOFT : COL_BG_LIGHT, COL_BORDER);
        prt_hz16_asc16_size(808, 603, 1, 1, "算法效率对比实验", COL_CYAN, "HZK\\HZK16");
    }
}

static void draw_order_status_bar(void)
{
    char buf[128];
    bar1(102, 58, 1023, 94, COL_CYAN_SOFT);
    Line1(102, 94, 1023, 94, COL_BORDER);
    sprintf(buf, "待办:%d单 | 在库:%d/30 | 低库预警:%d类 | 临期(<=15天):%d件 | 策略:%s",
            wms_pending_orders(), wms_total_stock(),
            wms_low_stock_alerts(), wms_expiring_count(15),
            wms_policy_name(wms_policy));
    prt_hz16_asc16_size(120, 68, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
}

static void draw_policy_btns(void)
{
    draw_ui_btn(776, 160, 990, 202, 3, wms_policy == POL_NEAREST ? COL_PRIMARY : COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(800, 173, 1, 1, "最近空位优先 (省程)", COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(776, 212, 990, 254, 3, wms_policy == POL_FIFO ? COL_PRIMARY : COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(800, 225, 1, 1, "FIFO 先进先出 (防滞)", COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(776, 264, 990, 306, 3, wms_policy == POL_FEFO ? COL_PRIMARY : COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(800, 277, 1, 1, "FEFO 先过期出 (冷链)", COL_TEXT_DARK, "HZK\\HZK16");
}

static void draw_order_table(int sel_idx)
{
    int list[10], cnt = 0, r, ry, idx;
    char buf[128];
    const char *cat_str[3] = {"A类(一)", "B类(二)", "C类(三)"};
    const char *prio_str[3] = {"低", "普通", "紧急"};
    unsigned int prio_bg[3];
    prio_bg[0] = COL_BG_LIGHT; prio_bg[1] = COL_CYAN_SOFT; prio_bg[2] = COL_DANGER_BG;

    bar1(122, 154, 740, 742, COL_WHITE);
    collect_visible_orders(list, &cnt);
    if (cnt == 0)
    {
        prt_hz16_asc16_size(300, 380, 1, 1, "当前工单队列为空，请在右侧新建工单或点击智能补货", COL_TEXT_SUB, "HZK\\HZK16");
    }
    else
    {
        for (r = 0; r < cnt; r++)
        {
            WMSOrder *o;
            int sel;
            unsigned int row_bg;
            idx = list[r];
            o = &wms_orders[idx];
            ry = 160 + r * 52;
            sel = (idx == sel_idx);
            row_bg = sel ? COL_WARN_BG : (o->status == ORD_DONE ? COL_BG_LIGHT : COL_WHITE);

            bar1(128, ry, 734, ry + 44, row_bg);
            bar2(128, ry, 734, ry + 44, sel ? COL_BORDER : COL_BORDER_SOFT);
            bar1(130, ry + 4, 136, ry + 40,
                 o->priority == PRIO_HIGH ? COL_DANGER : (o->priority == PRIO_NORM ? COL_CYAN : COL_BORDER_SOFT));

            sprintf(buf, "#%03d", o->id);
            prt_hz16_asc16_size(144, ry + 14, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

            bar1(192, ry + 10, 238, ry + 34, o->type == ORD_IN ? COL_SUCCESS_BG : COL_WARN_BG);
            bar2(192, ry + 10, 238, ry + 34, COL_BORDER);
            prt_hz16_asc16_size(200, ry + 14, 1, 1, o->type == ORD_IN ? "入库" : "出库", COL_TEXT_DARK, "HZK\\HZK16");

            prt_hz16_asc16_size(250, ry + 14, 1, 1, (char *)cat_str[o->category], COL_TEXT_DARK, "HZK\\HZK16");

            sprintf(buf, "%d件", o->qty);
            prt_hz16_asc16_size(324, ry + 14, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");

            bar1(370, ry + 10, 418, ry + 34, prio_bg[o->priority]);
            bar2(370, ry + 10, 418, ry + 34, COL_BORDER);
            prt_hz16_asc16_size(378, ry + 14, 1, 1, (char *)prio_str[o->priority], COL_TEXT_DARK, "HZK\\HZK16");

            prt_hz16_asc16_size(430, ry + 14, 1, 1,
                                o->status == ORD_DONE ? "已完成" : "待执行",
                                o->status == ORD_DONE ? COL_SUCCESS_DARK : COL_CYAN, "HZK\\HZK16");
            prt_hz16_asc16_size(492, ry + 14, 1, 1, o->note, COL_TEXT_SUB, "HZK\\HZK16");
        }
    }
    prt_hz16_asc16_size(134, 706, 1, 1, "点击任意行选中；执行时将自动按 [紧急 -> 普通 -> 低] 优先级排序调度", COL_TEXT_SUB, "HZK\\HZK16");
}

/* 交互式自定义工单创建弹窗：支持任选类型/货类/数量/优先级 */
static void draw_builder_body(int type, int cat, int qty, int prio, int hov)
{
    int x1 = 232, y1 = 154, y2 = 612, i;
    char buf[64];
    const char *cn[3] = {"A类 电子", "B类 机械", "C类 冷链"};
    const char *pn[3] = {"低优先", "普通", "紧急"};

    /* 类型 */
    prt_hz16_asc16_size(x1 + 28, y1 + 78, 1, 1, "工单类型:", COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(x1 + 124, y1 + 66, x1 + 318, y1 + 106, 3, type == ORD_IN ? COL_SUCCESS : COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(x1 + 178, y1 + 78, 1, 1, "采购入库", COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(x1 + 336, y1 + 66, x1 + 530, y1 + 106, 3, type == ORD_OUT ? COL_DANGER_HOV : COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(x1 + 390, y1 + 78, 1, 1, "订单出库", COL_TEXT_DARK, "HZK\\HZK16");

    /* 货类（带实时库存显示） */
    prt_hz16_asc16_size(x1 + 28, y1 + 146, 1, 1, "货物类别:", COL_TEXT_DARK, "HZK\\HZK16");
    for (i = 0; i < 3; i++)
    {
        int bx = x1 + 124 + i * 138;
        draw_ui_btn(bx, y1 + 128, bx + 128, y1 + 184, 3, cat == i ? COL_PRIMARY : COL_WHITE, COL_BORDER);
        prt_hz16_asc16_size(bx + 18, y1 + 136, 1, 1, (char *)cn[i], COL_TEXT_DARK, "HZK\\HZK16");
        sprintf(buf, "存 %d/10", wms_cat_stock(i));
        prt_hz16_asc16_size(bx + 28, y1 + 158, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
    }

    /* 数量 1..5 */
    prt_hz16_asc16_size(x1 + 28, y1 + 224, 1, 1, "调度数量:", COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(x1 + 124, y1 + 210, x1 + 184, y1 + 252, 3, qty > 1 ? COL_CYAN_SOFT : COL_BG_LIGHT, COL_BORDER);
    put_asc16_size(x1 + 144, y1 + 218, 2, 2, "-", COL_TEXT_DARK);
    bar1(x1 + 196, y1 + 212, x1 + 292, y1 + 250, COL_BG_LIGHT);
    bar2(x1 + 196, y1 + 212, x1 + 292, y1 + 250, COL_BORDER);
    sprintf(buf, "%d 件", qty);
    prt_hz16_asc16_size(x1 + 224, y1 + 223, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    draw_ui_btn(x1 + 304, y1 + 210, x1 + 364, y1 + 252, 3, qty < 5 ? COL_CYAN_SOFT : COL_BG_LIGHT, COL_BORDER);
    put_asc16_size(x1 + 324, y1 + 218, 2, 2, "+", COL_TEXT_DARK);
    prt_hz16_asc16_size(x1 + 380, y1 + 224, 1, 1, "(单次 1-5 件)", COL_TEXT_SUB, "HZK\\HZK16");

    /* 优先级 */
    prt_hz16_asc16_size(x1 + 28, y1 + 296, 1, 1, "优先级:  ", COL_TEXT_DARK, "HZK\\HZK16");
    for (i = 0; i < 3; i++)
    {
        int bx = x1 + 124 + i * 138;
        unsigned int col = (prio == i) ? (i == 2 ? COL_DANGER_HOV : (i == 1 ? COL_CYAN_SOFT : COL_PRIMARY)) : COL_WHITE;
        draw_ui_btn(bx, y1 + 282, bx + 128, y1 + 324, 3, col, COL_BORDER);
        prt_hz16_asc16_size(bx + 36, y1 + 295, 1, 1, (char *)pn[i], COL_TEXT_DARK, "HZK\\HZK16");
    }

    /* 底部确认 / 取消 */
    draw_ui_btn(x1 + 86, y2 - 74, x1 + 266, y2 - 22, 3, hov == 1 ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
    puthz(x1 + 128, y2 - 61, "确认创建", 24, 24, COL_TEXT_DARK);
    draw_ui_btn(x1 + 296, y2 - 74, x1 + 476, y2 - 22, 3, hov == 2 ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
    puthz(x1 + 362, y2 - 61, "取消", 24, 24, COL_TEXT_DARK);
}

static int wms_order_dialog(int init_type, int init_prio)
{
    int x1 = 232, y1 = 154, x2 = 792, y2 = 612;
    int type = init_type, cat = 0, qty = 2, prio = init_prio;
    int hov = 0, new_hov, key, i;
    char note[20];

    /* 默认选中库存最低（入库）或库存最高（出库）的类别，更贴合实际业务 */
    if (type == ORD_IN)
    {
        int mn = 99;
        for (i = 0; i < 3; i++) if (wms_cat_stock(i) < mn) { mn = wms_cat_stock(i); cat = i; }
    }
    else
    {
        int mx = -1;
        for (i = 0; i < 3; i++) if (wms_cat_stock(i) > mx) { mx = wms_cat_stock(i); cat = i; }
    }

    mouse_off(&mouse);
    draw_card(x1, y1, x2, y2, 3, COL_WHITE, COL_BORDER);
    bar1(x1 + 2, y1 + 2, x2 - 2, y1 + 48, COL_CYAN_SOFT);
    Line1(x1, y1 + 48, x2, y1 + 48, COL_BORDER);
    draw_pixel_sailboat_small(x1 + 18, y1 + 16);
    puthz(x1 + 48, y1 + 12, "新建自定义调度工单", 24, 24, COL_TEXT_DARK);
    draw_builder_body(type, cat, qty, prio, 0);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        new_hov = 0;
        if (MouseIn(x1 + 86, y2 - 74, x1 + 266, y2 - 22)) new_hov = 1;
        else if (MouseIn(x1 + 296, y2 - 74, x1 + 476, y2 - 22)) new_hov = 2;
        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov == 1 || new_hov == 1)
            {
                draw_ui_btn(x1 + 86, y2 - 74, x1 + 266, y2 - 22, 3, new_hov == 1 ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
                puthz(x1 + 128, y2 - 61, "确认创建", 24, 24, COL_TEXT_DARK);
            }
            if (hov == 2 || new_hov == 2)
            {
                draw_ui_btn(x1 + 296, y2 - 74, x1 + 476, y2 - 22, 3, new_hov == 2 ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER);
                puthz(x1 + 362, y2 - 61, "取消", 24, 24, COL_TEXT_DARK);
            }
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(x1 + 124, y1 + 66, x1 + 318, y1 + 106)) { type = ORD_IN; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 336, y1 + 66, x1 + 530, y1 + 106)) { type = ORD_OUT; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 124, y1 + 128, x1 + 252, y1 + 184)) { cat = 0; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 262, y1 + 128, x1 + 390, y1 + 184)) { cat = 1; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 400, y1 + 128, x1 + 528, y1 + 184)) { cat = 2; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 124, y1 + 210, x1 + 184, y1 + 252) && qty > 1) { qty--; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 304, y1 + 210, x1 + 364, y1 + 252) && qty < 5) { qty++; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 124, y1 + 282, x1 + 252, y1 + 324)) { prio = 0; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 262, y1 + 282, x1 + 390, y1 + 324)) { prio = 1; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 400, y1 + 282, x1 + 528, y1 + 324)) { prio = 2; mouse_off(&mouse); draw_builder_body(type, cat, qty, prio, hov); mouse_on(mouse); }
        else if (mouse_click(x1 + 86, y2 - 74, x1 + 266, y2 - 22))
        {
            if (type == ORD_IN) strcpy(note, prio == PRIO_HIGH ? "加急采购入库" : "自定义入库单");
            else strcpy(note, prio == PRIO_HIGH ? "客户加急出库" : "自定义出库单");
            wms_add_order(type, cat, qty, prio, note);
            wms_log("NEW", note);
            return 1;
        }
        else if (mouse_click(x1 + 296, y2 - 74, x1 + 476, y2 - 22)) return 0;

        if (kbhit())
        {
            key = getch();
            if (key == 0x1B) return 0;
            if (key == 0x0D)
            {
                if (type == ORD_IN) strcpy(note, prio == PRIO_HIGH ? "加急采购入库" : "自定义入库单");
                else strcpy(note, prio == PRIO_HIGH ? "客户加急出库" : "自定义出库单");
                wms_add_order(type, cat, qty, prio, note);
                wms_log("NEW", note);
                return 1;
            }
        }
        delay(10);
    }
}

void draw_wms_order_menu(int sel_idx, int hov)
{
    draw_dotgrid_bg();
    draw_sidebar(1);

    /* 顶部标题栏 */
    bar1(102, 0, 1023, 56, COL_WHITE);
    Line1(102, 56, 1023, 56, COL_BORDER);
    Line1(102, 57, 1023, 57, COL_BORDER);
    draw_pixel_sailboat_small(124, 20);
    puthz(152, 16, "工单调度与策略中心", 24, 24, COL_TEXT_DARK);
    bar1(152, 51, 300, 56, COL_PRIMARY);

    draw_order_status_bar();

    /* 左侧：真实工单队列数据表 */
    draw_card(120, 110, 742, 744, 3, COL_WHITE, COL_BORDER);
    bar1(122, 112, 740, 152, COL_CYAN_SOFT);
    Line1(120, 152, 742, 152, COL_BORDER);
    prt_hz16_asc16_size(134, 124, 1, 1, "单号   类型   货类    数量  优先级  状态    备注", COL_TEXT_DARK, "HZK\\HZK16");
    draw_order_table(sel_idx);

    /* 右侧：出库策略切换 + 工单操作面板 */
    draw_card(762, 110, 1004, 316, 3, COL_WHITE, COL_BORDER);
    bar1(764, 112, 1002, 148, COL_CYAN_SOFT);
    Line1(762, 148, 1004, 148, COL_BORDER);
    prt_hz16_asc16_size(778, 122, 1, 1, "出入库分配策略", COL_TEXT_DARK, "HZK\\HZK16");
    draw_policy_btns();

    /* 快捷工单生成 */
    draw_card(762, 332, 1004, 744, 3, COL_WHITE, COL_BORDER);
    bar1(764, 334, 1002, 370, COL_WARN_BG);
    Line1(762, 370, 1004, 370, COL_BORDER);
    prt_hz16_asc16_size(778, 344, 1, 1, "快捷工单操作", COL_TEXT_DARK, "HZK\\HZK16");

    draw_order_action_btn(1, hov == 1);
    draw_order_action_btn(2, hov == 2);
    draw_order_action_btn(3, hov == 3);
    draw_order_action_btn(5, hov == 5);
    draw_order_action_btn(6, hov == 6);
    draw_order_action_btn(7, hov == 7);
    draw_order_action_btn(4, hov == 4);
}

static void execute_order_queue(ROHEAD *rohp, SHHEAD *shhp, int *item)
{
    int idx, i, o_item[3], robonum, ran = 0;
    Robot *robot = NULL;
    char msg[96];

    if (rohp == NULL || rohp->length <= 0)
    {
        mouse_off(&mouse);
        draw_toast(240, 340, 760, 412, "请先在左侧 [设置人机] 配置至少 1 台 AGV！", 2);
        mouse_on(mouse);
        delay(900);
        return;
    }

    robonum = rohp->length;
    while ((idx = wms_pick_next_order_idx()) >= 0)
    {
        WMSOrder *o = &wms_orders[idx];
        o_item[0] = o_item[1] = o_item[2] = 0;

        if (o->type == ORD_IN)
        {
            int free_cnt = wms_cat_free(o->category);
            if (free_cnt <= 0) { o->status = ORD_DONE; continue; }
            o_item[o->category] = (o->qty <= free_cnt) ? o->qty : free_cnt;

            mouse_off(&mouse);
            draw_auto_in(rohp);
            reset_shelf(shhp, o_item);
            robot = createRoboList(rohp);
            if (robot != NULL)
            {
                turn_list(rohp, robot);
                path_in(robot, robonum, o_item, shhp);
                turn_list_back(rohp, robot);
                freeRoboList(robot); robot = NULL; robotlist = NULL;
            }
            for (i = 0; i < o_item[o->category]; i++)
                wms_putaway_bin(o->category, NULL, NULL, NULL);
            mouse_on(mouse);
        }
        else
        {
            int stk = wms_cat_stock(o->category);
            if (stk <= 0) { o->status = ORD_DONE; continue; }
            o_item[o->category] = (o->qty <= stk) ? o->qty : stk;

            mouse_off(&mouse);
            draw_auto_out(rohp);
            reset_shelf(shhp, o_item);
            init_item(o_item, shhp);
            robot = createRoboList(rohp);
            if (robot != NULL)
            {
                turn_list(rohp, robot);
                path_out(robot, robonum, o_item, shhp);
                turn_list_back(rohp, robot);
                freeRoboList(robot); robot = NULL; robotlist = NULL;
            }
            for (i = 0; i < o_item[o->category]; i++)
                wms_pick_bin(o->category, NULL, NULL, NULL, NULL);
            mouse_on(mouse);
        }

        o->status = ORD_DONE;
        ran++;
        sprintf(msg, "完成工单#%03d (%d件)", o->id, o_item[o->category]);
        wms_log("ORD", msg);
        wms_sync_stats();
        wms_save();
        item[0] = item[1] = item[2] = 0;
        item[o->category] = o_item[o->category];
        timestep = (timestep % 3) + 1;
        if (report_count < 3) report_count++;
        update_report(robonum, item, NULL, o->type == ORD_IN ? 0 : 1, 1);
    }

    if (ran > 0)
    {
        mouse_off(&mouse);
        draw_toast(240, 340, 760, 412, "全部待办工单已按优先级执行完毕并存档！", 1);
        mouse_on(mouse);
        delay(900);
    }
}

int wms_order_menu(int *flag, int *item, ROHEAD *rohp, SHHEAD *shhp)
{
    int sel_idx = -1, side_hov = -1, hov = 0, new_hov;
    int list[10], cnt = 0, r;

    mouse_off(&mouse);
    draw_wms_order_menu(sel_idx, 0);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        update_sidebar_hover(1, &side_hov);

        new_hov = 0;
        if (MouseIn(776, 382, 990, 424)) new_hov = 1;
        else if (MouseIn(776, 434, 990, 476)) new_hov = 2;
        else if (MouseIn(776, 486, 990, 528)) new_hov = 3;
        else if (MouseIn(776, 538, 878, 578)) new_hov = 5;
        else if (MouseIn(888, 538, 990, 578)) new_hov = 6;
        else if (MouseIn(776, 590, 990, 632)) new_hov = 7;
        else if (MouseIn(776, 650, 990, 728)) new_hov = 4;
        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov > 0) draw_order_action_btn(hov, 0);
            if (new_hov > 0) draw_order_action_btn(new_hov, 1);
            mouse_on(mouse);
            hov = new_hov;
        }

        /* 选中工单行（局部无闪烁刷新） */
        collect_visible_orders(list, &cnt);
        for (r = 0; r < cnt; r++)
        {
            int ry = 160 + r * 52;
            if (mouse_click(128, ry, 734, ry + 44))
            {
                sel_idx = list[r];
                mouse_off(&mouse); draw_order_table(sel_idx); mouse_on(mouse);
            }
        }

        /* 切换策略（局部刷新策略卡 + 状态条） */
        if (mouse_click(776, 160, 990, 202))
        {
            wms_policy = POL_NEAREST; wms_save(); wms_log("POL", "切换为最近空位优先");
            mouse_off(&mouse); draw_policy_btns(); draw_order_status_bar(); mouse_on(mouse);
        }
        else if (mouse_click(776, 212, 990, 254))
        {
            wms_policy = POL_FIFO; wms_save(); wms_log("POL", "切换为FIFO先进先出");
            mouse_off(&mouse); draw_policy_btns(); draw_order_status_bar(); mouse_on(mouse);
        }
        else if (mouse_click(776, 264, 990, 306))
        {
            wms_policy = POL_FEFO; wms_save(); wms_log("POL", "切换为FEFO先过期出");
            mouse_off(&mouse); draw_policy_btns(); draw_order_status_bar(); mouse_on(mouse);
        }
        /* + 自定义入库工单弹窗 */
        else if (mouse_click(776, 382, 990, 424))
        {
            wms_order_dialog(ORD_IN, PRIO_NORM);
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov); mouse_on(mouse);
        }
        /* + 自定义出库工单弹窗 */
        else if (mouse_click(776, 434, 990, 476))
        {
            wms_order_dialog(ORD_OUT, PRIO_HIGH);
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov); mouse_on(mouse);
        }
        /* + 智能补货（自动检测低于阈值的货架并生成高优先级补货单） */
        else if (mouse_click(776, 486, 990, 528))
        {
            int c, added = 0;
            for (c = 0; c < 3; c++)
            {
                int stk = wms_cat_stock(c);
                if (stk < wms_reorder_th[c])
                {
                    int need = wms_reorder_th[c] + 2 - stk;
                    if (need > 5) need = 5;
                    wms_add_order(ORD_IN, c, need, PRIO_HIGH, "低库自动补货");
                    added++;
                }
            }
            if (added == 0) wms_add_order(ORD_IN, 0, 2, PRIO_LOW, "安全库存备货");
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov);
            draw_toast(180, 650, 700, 694,
                       added > 0 ? "已为全部低库存货架生成高优补货单！" : "库存均充足，已添加常规备货单", 1);
            mouse_on(mouse);
        }
        /* 删除选中 */
        else if (mouse_click(776, 538, 878, 578))
        {
            if (sel_idx >= 0) { wms_delete_order(sel_idx); sel_idx = -1; }
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov); mouse_on(mouse);
        }
        /* 清理完成 */
        else if (mouse_click(888, 538, 990, 578))
        {
            wms_clear_done_orders(); sel_idx = -1;
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov); mouse_on(mouse);
        }
        /* 进入算法对比实验 */
        else if (mouse_click(776, 590, 990, 632))
        {
            *flag = 16; return 0;
        }
        /* 执行全部待办工单 */
        else if (mouse_click(776, 650, 990, 728))
        {
            execute_order_queue(rohp, shhp, item);
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, 0); mouse_on(mouse);
            hov = 0;
        }

        /* 新 8 项侧边栏跳转 */
        if (mouse_click(0, 0, 100, 49))          { *flag = 3;  return 0; }
        else if (mouse_click(0, 137, 100, 223))  { *flag = 4;  return 0; }
        else if (mouse_click(0, 224, 100, 310))  { *flag = 5;  return 0; }
        else if (mouse_click(0, 311, 100, 397))  { *flag = 6;  return 0; }
        else if (mouse_click(0, 398, 100, 484))  { *flag = 7;  return 0; }
        else if (mouse_click(0, 485, 100, 571))  { *flag = 10; return 0; }
        else if (mouse_click(0, 572, 100, 658))  { *flag = 14; return 0; }
        else if (mouse_click(0, 659, 100, 745))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_wms_order_menu(sel_idx, hov); mouse_on(mouse);
            side_hov = -1;
        }
        delay(10);
    }
}

/* ================= 调度算法对比实验室 ================= */

static void draw_bench_top_btn(int id, int active)
{
    if (id == 1)
    {
        draw_ui_btn(18, 10, 118, 52, 3, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
        puthz(44, 19, "返回", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 2)
    {
        draw_ui_btn(824, 10, 1004, 52, 3, active ? COL_SUCCESS : COL_SUCCESS_BG, COL_BORDER);
        prt_hz16_asc16_size(856, 23, 1, 1, "重新测算对比", COL_TEXT_DARK, "HZK\\HZK16");
    }
}

void draw_wms_bench_menu(int hov)
{
    int i, max_d = 1, max_s = 1;
    char buf[128];
    unsigned int bar_cols[3];
    bar_cols[0] = COL_SUCCESS;
    bar_cols[1] = COL_SKY;
    bar_cols[2] = COL_DANGER;

    draw_dotgrid_bg();

    /* 顶部栏 */
    bar1(0, 0, 1023, 64, COL_WHITE);
    Line1(0, 64, 1023, 64, COL_BORDER);
    Line1(0, 65, 1023, 65, COL_BORDER);
    draw_bench_top_btn(1, hov == 1);
    draw_pixel_sailboat_small(296, 24);
    puthz(328, 19, "多算法调度效率对比实验室", 24, 24, COL_TEXT_DARK);
    draw_bench_top_btn(2, hov == 2);

    for (i = 0; i < 3; i++)
    {
        if (wms_bench[i].total_dist > max_d) max_d = (int)wms_bench[i].total_dist;
        if (wms_bench[i].total_steps > max_s) max_s = (int)wms_bench[i].total_steps;
    }

    /* 上半区：三张算法指标卡 */
    for (i = 0; i < 3; i++)
    {
        int x1 = 44 + i * 316;
        draw_card(x1, 88, x1 + 296, 300, 3, COL_WHITE, COL_BORDER);
        bar1(x1 + 2, 90, x1 + 294, 134, i == 0 ? COL_SUCCESS_BG : (i == 1 ? COL_CYAN_SOFT : COL_DANGER_BG));
        Line1(x1, 134, x1 + 296, 134, COL_BORDER);
        prt_hz16_asc16_size(x1 + 18, 104, 1, 1, wms_bench[i].name, COL_TEXT_DARK, "HZK\\HZK16");

        sprintf(buf, "总行驶里程: %ld m", wms_bench[i].total_dist);
        prt_hz16_asc16_size(x1 + 18, 152, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
        sprintf(buf, "总仿真步数: %ld 步", wms_bench[i].total_steps);
        prt_hz16_asc16_size(x1 + 18, 184, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
        sprintf(buf, "路径拐弯数: %d 次", wms_bench[i].turns);
        prt_hz16_asc16_size(x1 + 18, 216, 1, 1, buf, COL_TEXT_SUB, "HZK\\HZK16");
        sprintf(buf, "预估能耗:   %d.%d%%",
                (int)wms_bench[i].est_energy,
                (int)(wms_bench[i].est_energy * 10) % 10);
        prt_hz16_asc16_size(x1 + 18, 248, 1, 1, buf, COL_CYAN, "HZK\\HZK16");
    }

    /* 下半区：可视化横向柱状对比图 */
    draw_card(44, 326, 972, 626, 3, COL_WHITE, COL_BORDER);
    bar1(46, 328, 970, 368, COL_CYAN_SOFT);
    Line1(44, 368, 972, 368, COL_BORDER);
    prt_hz16_asc16_size(64, 340, 1, 1, "同批次任务实测横向对比（柱越短效率越高）", COL_TEXT_DARK, "HZK\\HZK16");

    for (i = 0; i < 3; i++)
    {
        int ry = 398 + i * 72;
        int pct_d = (int)(wms_bench[i].total_dist * 100L / max_d);
        prt_hz16_asc16_size(68, ry + 8, 1, 1, wms_bench[i].name, COL_TEXT_DARK, "HZK\\HZK16");
        draw_progress_bar(240, ry + 4, 600, 26, pct_d, bar_cols[i]);
        sprintf(buf, "%ld m", wms_bench[i].total_dist);
        prt_hz16_asc16_size(860, ry + 8, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    }

    /* 结论卡片 */
    {
        long save_m = wms_bench[2].total_dist - wms_bench[0].total_dist;
        int save_pct = (wms_bench[2].total_dist > 0)
                       ? (int)(save_m * 100L / wms_bench[2].total_dist) : 0;
        draw_card(44, 648, 972, 742, 3, COL_WARN_BG, COL_BORDER);
        sprintf(buf, "结论：本系统 64x48 BFS + 最近指派较传统势场法节省里程 %ld m（降幅 %d%%），且彻底避免局部震荡。",
                save_m, save_pct);
        prt_hz16_asc16_size(70, 684, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    }
}

int wms_bench_menu(int *flag, int *item)
{
    int hov = 0, new_hov, key;

    wms_run_benchmark(item);
    mouse_off(&mouse);
    draw_wms_bench_menu(0);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        new_hov = 0;
        if (MouseIn(18, 10, 118, 52)) new_hov = 1;
        else if (MouseIn(824, 10, 1004, 52)) new_hov = 2;
        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov > 0) draw_bench_top_btn(hov, 0);
            if (new_hov > 0) draw_bench_top_btn(new_hov, 1);
            mouse_on(mouse);
            hov = new_hov;
        }
        if (mouse_click(18, 10, 118, 52)) { *flag = 15; return 0; }
        else if (mouse_click(824, 10, 1004, 52))
        {
            wms_run_benchmark(item);
            mouse_off(&mouse); draw_wms_bench_menu(hov);
            draw_toast(280, 654, 740, 704, "已基于当前货物配置完成重新测算！", 1);
            mouse_on(mouse);
        }
        if (kbhit()) { key = getch(); if (key == 0x1B) { *flag = 15; return 0; } }
        delay(10);
    }
}
