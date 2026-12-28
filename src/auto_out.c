#include "allfunc.h"

void draw_auto_out(ROHEAD *rohp)
{
    RONODE *p;
    bar1(0, 0, 1023, 767, COL_BG_CANVAS);
    draw_warehouse_map(0, 1);

    bar1(0, 0, 100, 767, COL_WHITE);
    Line1(100, 0, 100, 767, COL_BORDER);
    Line1(101, 0, 101, 767, COL_BORDER);
    draw_ui_btn(8, 8, 92, 48, 3, COL_PRIMARY, COL_BORDER);
    puthz(26, 15, "返回", 24, 24, COL_TEXT_DARK);
    bar1(8, 66, 92, 98, COL_WARN_BG);
    bar2(8, 66, 92, 98, COL_BORDER);
    prt_hz16_asc16_size(18, 74, 1, 1, "自动出库", COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(14, 114, 1, 1, "系统就绪", COL_TEXT_SUB, "HZK\\HZK16");

    draw_selecter();

    if (rohp != NULL)
    {
        p = rohp->head;
        while (p != NULL)
        {
            draw_robot_ex(p->robot.x, p->robot.y, 0, p->robot.id, (int)p->robot.energy, 0);
            p = p->next;
        }
    }
}

static void record_out_timestep(void)
{
    timestep = (timestep % 3) + 1;
    if (report_count < 3) report_count++;
}

int auto_out(int *flag, int *item, ROHEAD *rohp, SHHEAD *shhp)
{
    int i, key, ran_sim = 0;
    int robonum = (rohp != NULL) ? rohp->length : 0;
    Robot *robot = NULL;

    mouse_off(&mouse);
    draw_auto_out(rohp); reset_shelf(shhp, item); init_item(item, shhp);
    draw_toast(210, 4, 814, 38, "按 Enter 或点击 [开始模拟] 启动 · [低电测试] 可演示自主回充", 0);
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        key = kbhit() ? getch() : 0;

        if (key == 0x0D || mouse_click(932, 44, 1016, 96))
        {
            if (robot != NULL) { freeRoboList(robot); robot = NULL; robotlist = NULL; }
            mouse_off(&mouse);
            draw_auto_out(rohp); reset_shelf(shhp, item); init_item(item, shhp);
            robot = createRoboList(rohp);
            if (robot != NULL)
            {
                turn_list(rohp, robot);
                path_out(robot, robonum, item, shhp);
                turn_list_back(rohp, robot);
                ran_sim = 1;
                draw_auto_out(rohp);
                for (i = 1; i <= 3; i++) update_shelf(i, shhp);
                draw_toast(210, 4, 814, 38, "出库模拟完成！可点击 [显示轨迹] 或 [慢速/快速重演]", 1);
            }
            mouse_on(mouse);
        }
        else if (mouse_click(932, 106, 1016, 158))
        {
            mouse_off(&mouse); draw_auto_out(rohp); draw_planned_paths(robot); mouse_on(mouse);
        }
        else if (mouse_click(932, 168, 1016, 220))
        {
            mouse_off(&mouse); draw_trace(robonum); mouse_on(mouse);
        }
        else if (mouse_click(932, 230, 1016, 282))
        {
            mouse_off(&mouse); draw_auto_out(rohp); reset_shelf(shhp, item); init_item(item, shhp);
            watchMockout(robonum, 24, item); draw_auto_out(rohp); mouse_on(mouse);
        }
        else if (mouse_click(932, 292, 1016, 344))
        {
            mouse_off(&mouse); draw_auto_out(rohp); reset_shelf(shhp, item); init_item(item, shhp);
            watchMockout(robonum, 5, item); draw_auto_out(rohp); mouse_on(mouse);
        }
        else if (mouse_click(932, 354, 1016, 406))
        {
            if (rohp != NULL && rohp->head != NULL) rohp->head->robot.energy = 28.0f;
            mouse_off(&mouse); draw_auto_out(rohp); init_item(item, shhp);
            draw_toast(210, 4, 814, 38, "已将 R1 电量设为 28%，点击 [开始模拟] 观看自动回充！", 3);
            mouse_on(mouse);
        }
        else if (mouse_click(932, 416, 1016, 468))
        {
            quick_charge(rohp);
            mouse_off(&mouse); draw_auto_out(rohp);
            for (i = 1; i <= 3; i++) update_shelf(i, shhp);
            draw_toast(210, 4, 814, 38, "全部 AGV 已充满至 100%！", 1);
            mouse_on(mouse);
        }
        else if (mouse_click(932, 480, 1016, 522))
        {
            mouse_off(&mouse); draw_auto_out(rohp);
            for (i = 1; i <= 3; i++) update_shelf(i, shhp);
            mouse_on(mouse);
        }
        else if (mouse_click(0, 0, 100, 60) || key == 0x1B)
        {
            if (ran_sim && robot != NULL)
            {
                for (i = 0; i < 3; i++) statistics_out[i] += item[i];
                record_out_timestep();
                update_report(robonum, item, robot, 1, 1);
                turn_list_back(rohp, robot);
            }
            if (robot != NULL) { freeRoboList(robot); robot = NULL; robotlist = NULL; }
            *flag = 7; return 0;
        }
        delay(10);
    }
}

void path_out(Robot *robot, int robonum, int *item, SHHEAD *shhp)
{
    int i, j, k, original_stock[3], remaining_stock[3], delivered_items[3] = {0,0,0};
    int available_types[3], temp_item[3], shelf_slot_cnt[3], y_offsets[3] = {0, -54, 54};
    int num_available, completion_flag, selected_type, total_cnt, done_cnt = 0;
    int aborted = 0, delay_ms = 6;
    Robot *p;

    robotlist = robot;
    total_cnt = item[0] + item[1] + item[2];
    for (i = 0; i < 3; i++) { original_stock[i] = item[i]; remaining_stock[i] = item[i]; }

    while (!aborted)
    {
        completion_flag = 1;
        for (i = 0; i < 3; i++)
            if (delivered_items[i] < original_stock[i]) { completion_flag = 0; break; }
        if (completion_flag) break;

        temp_item[0] = temp_item[1] = temp_item[2] = 0;
        shelf_slot_cnt[0] = shelf_slot_cnt[1] = shelf_slot_cnt[2] = 0;
        k = 0; p = robot;
        while (p != NULL && k < 3)
        {
            num_available = 0;
            for (j = 0; j < 3; j++)
                if (remaining_stock[j] > 0) available_types[num_available++] = j;
            if (num_available == 0)
            {
                temp_item[k] = 0; p->cargo_type = 0; setTarget(p, p->x, p->y); p->reached = 1;
                k++; p = p->next; continue;
            }
            selected_type = available_types[rand() % num_available];
            remaining_stock[selected_type]--;
            temp_item[k] = selected_type + 1; p->cargo_type = 0;

            if (temp_item[k] == 1)
            { int off = y_offsets[shelf_slot_cnt[0]++ % 3]; setTarget(p, point[5].x, point[5].y + off); }
            else if (temp_item[k] == 2)
            {
                int pt = (shelf_slot_cnt[1] % 2 == 0) ? 6 : 7;
                int off = (shelf_slot_cnt[1]++ >= 2) ? -54 : 0;
                setTarget(p, point[pt].x, point[pt].y + off);
            }
            else
            { int off = y_offsets[shelf_slot_cnt[2]++ % 3]; setTarget(p, point[8].x, point[8].y + off); }
            k++; p = p->next;
        }

        robotlist = robot;
        mainLoopEx(robonum, &aborted, &delay_ms, done_cnt, total_cnt, 1);
        if (aborted) break;

        k = 0; p = robot;
        while (p != NULL && k < 3)
        {
            if (temp_item[k] != 0)
            {
                p->cargo_type = temp_item[k];
                item_out(shhp, p->cargo_type);
                update_shelf(p->cargo_type, shhp);
                setTarget(p, point[8 + p->id].x, point[8 + p->id].y);
            }
            else { setTarget(p, point[8 + p->id].x, point[8 + p->id].y); p->reached = 1; }
            k++; p = p->next;
        }

        robotlist = robot;
        mainLoopEx(robonum, &aborted, &delay_ms, done_cnt, total_cnt, 1);
        if (aborted) break;

        k = 0; p = robot;
        while (p != NULL && k < 3)
        {
            if (temp_item[k] != 0)
            { delivered_items[temp_item[k] - 1]++; done_cnt++; p->cargo_type = 0; temp_item[k] = 0; }
            k++; p = p->next;
        }
    }
}

void init_item(int *item, SHHEAD *shhp)
{
    int i, j, type = 0, cnt;
    SHNODE *p;
    if (shhp == NULL) return;
    p = shhp->head;
    while (p != NULL && type < 3)
    {
        cnt = item[type]; if (cnt < 0) cnt = 0; if (cnt > 10) cnt = 10;
        p->shelf.num = cnt;
        for (i = 0; i < 2; i++)
            for (j = 0; j < 5; j++)
                p->shelf.item[i][j] = (i * 5 + j < cnt) ? 1 : 0;
        update_shelf(p->shelf.type, shhp);
        p = p->next; type++;
    }
}

void item_out(SHHEAD *hp, int type)
{
    int idx; SHNODE *p;
    if (type < 1 || type > 3 || hp == NULL) return;
    p = find_shelf(type, hp);
    if (p == NULL || p->shelf.num <= 0) return;
    p->shelf.num--; idx = p->shelf.num;
    p->shelf.item[idx / 5][idx % 5] = 0;
}
