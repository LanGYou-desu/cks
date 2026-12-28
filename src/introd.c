#include "allfunc.h"

static void draw_intro_btn(int id, int page, int active)
{
    if (id == 1)
    {
        draw_ui_btn(20, 18, 122, 60, 10, active ? COL_CYAN_SOFT : COL_WHITE,
                    active ? COL_PRIMARY : COL_BORDER);
        puthz(46, 27, "返回", 24, 24, active ? COL_PRIMARY : COL_TEXT_DARK);
    }
    else if (id == 2 && page > 1)
    {
        draw_ui_btn(20, 720, 144, 758, 10, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_PRIMARY);
        puthz(44, 727, "上一页", 24, 24, COL_TEXT_DARK);
    }
    else if (id == 3 && page < 3)
    {
        draw_ui_btn(880, 720, 1004, 758, 10, active ? COL_PRIMARY_HOV : COL_PRIMARY, COL_PRIMARY);
        puthz(904, 727, "下一页", 24, 24, COL_TEXT_DARK);
    }
}

static void draw_intro_chrome(int page, int hov)
{
    int i;
    char pstr[16];

    draw_intro_btn(1, page, hov == 1);

    /* 极简纯白底部翻页导航条 */
    bar1(0, 712, 1023, 767, COL_WHITE);
    Line1(0, 711, 1023, 711, COL_BORDER);

    draw_intro_btn(2, page, hov == 2);
    draw_intro_btn(3, page, hov == 3);

    for (i = 1; i <= 3; i++)
    {
        Circlefill(472 + (i - 1) * 40, 739, (i == page) ? 7 : 4, (i == page) ? COL_PRIMARY : COL_BORDER);
    }
    sprintf(pstr, "第 %d / 3 页", page);
    prt_hz16_asc16_size(240, 731, 1, 1, pstr, COL_TEXT_DARK, "HZK\\HZK16");
    prt_hz16_asc16_size(646, 731, 1, 1, "键盘 A/D 翻页  |  ESC 返回", COL_TEXT_SUB, "HZK\\HZK16");
}

void draw_introduction(void)
{
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    Readbmp64k(0, 0, "image\\intro1.bmp");
    draw_intro_chrome(1, 0);
}

void draw_second_introduction(void)
{
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    Readbmp64k(0, 0, "image\\intro2.bmp");
    draw_intro_chrome(2, 0);
}

void draw_third_introduction(void)
{
    bar1(0, 0, 1023, 767, COL_BG_LIGHT);
    Readbmp64k(0, 0, "image\\intro3.bmp");
    draw_intro_chrome(3, 0);
}

static void show_intro_page(int page)
{
    mouse_off(&mouse);
    if (page == 1) draw_introduction();
    else if (page == 2) draw_second_introduction();
    else draw_third_introduction();
    mouse_on(mouse);
}

int introduction(int *flag)
{
    int page = 1, hov = 0, new_hov, key;

    show_intro_page(page);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);

        new_hov = 0;
        if (MouseIn(20, 18, 122, 60)) new_hov = 1;
        else if (page > 1 && MouseIn(20, 720, 144, 758)) new_hov = 2;
        else if (page < 3 && MouseIn(880, 720, 1004, 758)) new_hov = 3;

        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov > 0) draw_intro_btn(hov, page, 0);
            if (new_hov > 0) draw_intro_btn(new_hov, page, 1);
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(20, 18, 122, 60)) { *flag = 3; return 0; }
        if (page > 1 && mouse_click(20, 720, 144, 758)) { page--; hov = 0; show_intro_page(page); }
        else if (page < 3 && mouse_click(880, 720, 1004, 758)) { page++; hov = 0; show_intro_page(page); }

        if (kbhit())
        {
            key = getch();
            if (key == 0x1B) { *flag = 3; return 0; }
            else if ((key == 'a' || key == 'A' || key == 75) && page > 1) { page--; hov = 0; show_intro_page(page); }
            else if ((key == 'd' || key == 'D' || key == 77) && page < 3) { page++; hov = 0; show_intro_page(page); }
        }
        delay(10);
    }
}
