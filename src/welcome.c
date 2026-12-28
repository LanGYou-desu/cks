#include "allfunc.h"

int login_flag = 0;

static void draw_welcome_btn(int idx, int hover)
{
    if (idx == 0)
    {
        draw_pill_btn(340, 290, 684, 362,
                      hover ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER, hover);
        puthz(464, 314, "用户登录", 24, 24, COL_TEXT_DARK);
    }
    else if (idx == 1)
    {
        draw_pill_btn(340, 382, 684, 454,
                      hover ? COL_CYAN_SOFT : COL_WHITE, COL_BORDER, hover);
        puthz(464, 406, "账号注册", 24, 24, COL_TEXT_DARK);
    }
    else if (idx == 2)
    {
        draw_pill_btn(340, 474, 684, 540,
                      hover ? COL_SUCCESS_BG : COL_WHITE, COL_BORDER, hover);
        puthz(464, 495, "游客体验", 24, 24, COL_CYAN);
    }
    else if (idx == 3)
    {
        draw_pill_btn(340, 560, 684, 622,
                      hover ? COL_DANGER_BG : COL_WHITE, COL_BORDER, hover);
        puthz(464, 579, "退出系统", 24, 24, COL_DANGER);
    }
}

void draw_welcome(void)
{
    int i;
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    Readbmp64k(0, 0, "image\\welcome.bmp");

    for (i = 0; i < 4; i++)
    {
        draw_welcome_btn(i, 0);
        delay(35);
    }

    /* LanGYou Archive 标志性公告底条 */
    bar1(0, 724, 1023, 767, COL_CYAN_SOFT);
    Line1(0, 723, 1023, 723, COL_BORDER);
    Line1(0, 724, 1023, 724, COL_BORDER);
    draw_pixel_sailboat_small(22, 738);
    prt_hz16_asc16_size(52, 739, 1, 1, "公告栏  CKS Warehouse v3.0 智能仓储版 · 默认体验账号: admin / admin · 免登录可游客体验", COL_TEXT_DARK, "HZK\\HZK16");
}

int welcome(int *flag)
{
    int hov = -1, new_hov, key;

    mouse_off(&mouse);
    draw_welcome();
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);

        new_hov = -1;
        if (MouseIn(340, 290, 684, 362)) new_hov = 0;
        else if (MouseIn(340, 382, 684, 454)) new_hov = 1;
        else if (MouseIn(340, 474, 684, 540)) new_hov = 2;
        else if (MouseIn(340, 560, 684, 622)) new_hov = 3;

        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov >= 0) draw_welcome_btn(hov, 0);
            if (new_hov >= 0) draw_welcome_btn(new_hov, 1);
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(340, 290, 684, 362)) { *flag = 1; return 0; }
        else if (mouse_click(340, 382, 684, 454)) { *flag = 2; return 0; }
        else if (mouse_click(340, 474, 684, 540))
        {
            login_flag = 0;
            strcpy(current_user, "游客模式");
            *flag = 3;
            return 0;
        }
        else if (mouse_click(340, 560, 684, 622))
        {
            if (confirm_dialog(1)) logout();
            mouse_off(&mouse); draw_welcome(); mouse_on(mouse);
            hov = -1;
        }

        if (kbhit())
        {
            key = getch();
            if (key == 0x1B)
            {
                if (confirm_dialog(1)) logout();
                mouse_off(&mouse); draw_welcome(); mouse_on(mouse);
                hov = -1;
            }
        }
        delay(10);
    }
}

void logout(void)
{
    int p;
    mouse_off(&mouse);
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    Readbmp64k(0, 0, "image\\goodbye.bmp");

    draw_card(262, 626, 762, 712, 3, COL_WHITE, COL_BORDER);
    prt_hz16_asc16_size(398, 644, 1, 1, "正在归档运行日志并安全退出...", COL_TEXT_DARK, "HZK\\HZK16");
    for (p = 0; p <= 100; p += 10)
    {
        draw_progress_bar(296, 678, 432, 16, p, COL_PRIMARY);
        delay(35);
    }

    wms_save();
    wms_log("EXIT", "系统安全退出并持久化存档");
    remove("report\\report1.txt");
    remove("report\\report2.txt");
    remove("report\\report3.txt");
    if (robotlist != NULL) { freeRoboList(robotlist); robotlist = NULL; }
    close_font_caches();
    CloseSVGA();
    exit(0);
}
