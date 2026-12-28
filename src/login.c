#include "allfunc.h"

static void redraw_field_text(int x1, int y1, int x2, int y2, const char *val, int masked, const char *placeholder, int focused)
{
    int i, len;
    draw_input_box(x1, y1, x2, y2, focused);
    len = (int)strlen(val);
    if (len == 0 && !focused)
    {
        prt_hz16_asc16_size(x1 + 14, y1 + 16, 1, 1, (char *)placeholder, COL_TEXT_SUB, "HZK\\HZK16");
    }
    else
    {
        for (i = 0; i < len; i++)
        {
            Put_Asc16_Size(x1 + 10 + i * 16, y1 + 10, 2, 2, masked ? '*' : val[i], COL_TEXT_DARK);
        }
    }
}

static void draw_back_topbtn(int hover)
{
    draw_ui_btn(24, 18, 126, 60, 3, hover ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER);
    puthz(50, 27, "返回", 24, 24, COL_TEXT_DARK);
}

void draw_register(void)
{
    draw_dotgrid_bg();
    draw_back_topbtn(0);

    draw_card(272, 92, 752, 692, 3, COL_WHITE, COL_BORDER);
    bar1(274, 94, 750, 152, COL_CYAN_SOFT);
    Line1(272, 152, 752, 152, COL_BORDER);
    Line1(272, 153, 752, 153, COL_BORDER);
    draw_pixel_sailboat_small(298, 114);
    puthz(330, 108, "创建新账号", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(530, 116, 1, 1, "解锁分析报告导出权限", COL_TEXT_SUB, "HZK\\HZK16");

    prt_hz16_asc16_size(322, 198, 1, 1, "账号（字母 / 数字 / 下划线）", COL_TEXT_DARK, "HZK\\HZK16");
    redraw_field_text(322, 224, 702, 272, "", 0, "请输入注册账号", 0);

    prt_hz16_asc16_size(322, 298, 1, 1, "密码（至少 3 位字符）", COL_TEXT_DARK, "HZK\\HZK16");
    redraw_field_text(322, 324, 702, 372, "", 1, "请输入登录密码", 0);

    prt_hz16_asc16_size(322, 398, 1, 1, "确认密码", COL_TEXT_DARK, "HZK\\HZK16");
    redraw_field_text(322, 424, 702, 472, "", 1, "请再次输入密码", 0);

    draw_pill_btn(322, 548, 702, 610, COL_PRIMARY, COL_BORDER, 0);
    puthz(464, 567, "立即注册", 24, 24, COL_TEXT_DARK);

    prt_hz16_asc16_size(420, 638, 1, 1, "已有账号？点击返回登录", COL_CYAN, "HZK\\HZK16");
}

int user_register(int *flag)
{
    USER temp;
    char judge[20];
    int hov = 0, new_hov, res;

    memset(&temp, 0, sizeof(temp));
    memset(judge, 0, sizeof(judge));

    mouse_off(&mouse);
    draw_register();
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        new_hov = 0;
        if (MouseIn(24, 18, 126, 60)) new_hov = 1;
        else if (MouseIn(322, 548, 702, 610)) new_hov = 2;
        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov == 1 || new_hov == 1) draw_back_topbtn(new_hov == 1);
            if (hov == 2 || new_hov == 2)
            {
                draw_pill_btn(322, 548, 702, 610, new_hov == 2 ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER, new_hov == 2);
                puthz(464, 567, "立即注册", 24, 24, COL_TEXT_DARK);
            }
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(322, 224, 702, 272))
        {
            mouse_off(&mouse); bar1(320, 488, 704, 536, COL_WHITE);
            draw_input_box(322, 224, 702, 272, 1);
            input(322, 224, temp.account, 16, 322, 224, 702, 272);
            redraw_field_text(322, 224, 702, 272, temp.account, 0, "请输入注册账号", 0);
            mouse_on(mouse);
        }
        else if (mouse_click(322, 324, 702, 372))
        {
            mouse_off(&mouse); bar1(320, 488, 704, 536, COL_WHITE);
            draw_input_box(322, 324, 702, 372, 1);
            Getcode(322, 324, temp.password, 16, 322, 324, 702, 372);
            redraw_field_text(322, 324, 702, 372, temp.password, 1, "请输入登录密码", 0);
            mouse_on(mouse);
        }
        else if (mouse_click(322, 424, 702, 472))
        {
            mouse_off(&mouse); bar1(320, 488, 704, 536, COL_WHITE);
            draw_input_box(322, 424, 702, 472, 1);
            Getcode(322, 424, judge, 16, 322, 424, 702, 472);
            redraw_field_text(322, 424, 702, 472, judge, 1, "请再次输入密码", 0);
            mouse_on(mouse);
        }
        else if (mouse_click(24, 18, 126, 60)) { *flag = 0; return 0; }
        else if (mouse_click(410, 628, 630, 662)) { *flag = 1; return 0; }
        else if (mouse_click(322, 548, 702, 610))
        {
            mouse_off(&mouse);
            if (temp.account[0] == '\0' || temp.password[0] == '\0' || judge[0] == '\0')
            { draw_toast(322, 492, 702, 532, "请完整填写账号与两次密码！", 2); mouse_on(mouse); }
            else if (strlen(temp.password) < 3)
            { draw_toast(322, 492, 702, 532, "密码长度至少需要 3 位字符！", 3); mouse_on(mouse); }
            else if (strcmp(temp.password, judge) != 0)
            { draw_toast(322, 492, 702, 532, "两次输入的密码不一致！", 2); mouse_on(mouse); }
            else
            {
                res = save_user(temp);
                if (res == 0) { draw_toast(322, 492, 702, 532, "注册成功！正在跳转登录...", 1); delay(550); *flag = 1; return 0; }
                else if (res == -2) { draw_toast(322, 492, 702, 532, "该账号已被注册，请更换账号！", 2); mouse_on(mouse); }
                else { draw_toast(322, 492, 702, 532, "用户数据写入失败！", 2); mouse_on(mouse); }
            }
        }
        delay(10);
    }
}

void draw_login(void)
{
    draw_dotgrid_bg();
    draw_back_topbtn(0);

    draw_card(272, 118, 752, 658, 3, COL_WHITE, COL_BORDER);
    bar1(274, 120, 750, 178, COL_CYAN_SOFT);
    Line1(272, 178, 752, 178, COL_BORDER);
    Line1(272, 179, 752, 179, COL_BORDER);
    draw_pixel_sailboat_small(298, 140);
    puthz(330, 134, "管理员登录", 24, 24, COL_TEXT_DARK);
    prt_hz16_asc16_size(540, 142, 1, 1, "CKS AGV 调度平台", COL_TEXT_SUB, "HZK\\HZK16");

    prt_hz16_asc16_size(322, 236, 1, 1, "登录账号", COL_TEXT_DARK, "HZK\\HZK16");
    redraw_field_text(322, 262, 702, 310, "", 0, "请输入账号 (默认: admin)", 0);

    prt_hz16_asc16_size(322, 336, 1, 1, "登录密码", COL_TEXT_DARK, "HZK\\HZK16");
    redraw_field_text(322, 362, 702, 410, "", 1, "请输入密码 (默认: admin)", 0);

    draw_pill_btn(322, 498, 702, 560, COL_PRIMARY, COL_BORDER, 0);
    puthz(464, 517, "立即登录", 24, 24, COL_TEXT_DARK);

    prt_hz16_asc16_size(368, 586, 1, 1, "体验账号: admin/admin  或  1/1", COL_TEXT_SUB, "HZK\\HZK16");
    prt_hz16_asc16_size(420, 616, 1, 1, "没有账号？点击此处注册", COL_CYAN, "HZK\\HZK16");
}

int login(int *flag)
{
    USER temp;
    int hov = 0, new_hov;
    memset(&temp, 0, sizeof(temp));

    mouse_off(&mouse);
    draw_login();
    mouse_on(mouse);
    mouse_wait_release();

    while (1)
    {
        mouse_show(&mouse);
        new_hov = 0;
        if (MouseIn(24, 18, 126, 60)) new_hov = 1;
        else if (MouseIn(322, 498, 702, 560)) new_hov = 2;
        if (new_hov != hov)
        {
            mouse_off(&mouse);
            if (hov == 1 || new_hov == 1) draw_back_topbtn(new_hov == 1);
            if (hov == 2 || new_hov == 2)
            {
                draw_pill_btn(322, 498, 702, 560, new_hov == 2 ? COL_PRIMARY_HOV : COL_PRIMARY, COL_BORDER, new_hov == 2);
                puthz(464, 517, "立即登录", 24, 24, COL_TEXT_DARK);
            }
            mouse_on(mouse);
            hov = new_hov;
        }

        if (mouse_click(322, 262, 702, 310))
        {
            mouse_off(&mouse); bar1(320, 428, 704, 480, COL_WHITE);
            draw_input_box(322, 262, 702, 310, 1);
            input(322, 262, temp.account, 16, 322, 262, 702, 310);
            redraw_field_text(322, 262, 702, 310, temp.account, 0, "请输入账号 (默认: admin)", 0);
            mouse_on(mouse);
        }
        else if (mouse_click(322, 362, 702, 410))
        {
            mouse_off(&mouse); bar1(320, 428, 704, 480, COL_WHITE);
            draw_input_box(322, 362, 702, 410, 1);
            Getcode(322, 362, temp.password, 16, 322, 362, 702, 410);
            redraw_field_text(322, 362, 702, 410, temp.password, 1, "请输入密码 (默认: admin)", 0);
            mouse_on(mouse);
        }
        else if (mouse_click(24, 18, 126, 60)) { *flag = 0; return 0; }
        else if (mouse_click(410, 608, 630, 642)) { *flag = 2; return 0; }
        else if (mouse_click(322, 498, 702, 560))
        {
            mouse_off(&mouse);
            if (temp.account[0] == '\0' || temp.password[0] == '\0')
            { draw_toast(322, 434, 702, 476, "请填写完整的账号与密码！", 2); mouse_on(mouse); }
            else if (Check_info("user\\user.dat", temp.account, temp.password) == 0)
            {
                login_flag = 1;
                strncpy(current_user, temp.account, 19); current_user[19] = '\0';
                draw_toast(322, 434, 702, 476, "验证通过，正在进入总控台...", 1);
                delay(450); *flag = 3; return 0;
            }
            else
            { draw_toast(322, 434, 702, 476, "账号不存在或密码错误！", 2); mouse_on(mouse); }
        }
        delay(10);
    }
}

void Getinfo(int x1, int y1, char *name, int num, int a1, int b1, int c1, int d1)
{ input(x1, y1, name, num, a1, b1, c1, d1); }

void Getcode(int x1, int y1, char *code, int num, int a1, int b1, int c1, int d1)
{
    int i = 0, k, key, ch, border = x1 + 10, cy = y1 + 10, max_chars = num > 18 ? 18 : num;
    i = (int)strlen(code);
    for (k = 0; k < i; k++) Put_Asc16_Size(border + k * 16, cy, 2, 2, '*', COL_TEXT_DARK);
    border += 16 * i;
    while (bioskey(1)) bioskey(0);
    mouse_wait_release();
    while (1)
    {
        show_gb(border, cy + 2);
        for (k = 0; k < 45; k++) { delay(4); if (bioskey(1) || (MouseGet(&mouse) & 1)) break; }
        if (bioskey(1))
        {
            key = bioskey(0); ch = key & 0x00FF;
            if (ch == '\r' || ch == '\n' || ch == 0x1B || ch == '\t') break;
            else if (ch == '\b' && i > 0)
            { bar1(border, cy-2, border+4, cy+30, COL_WHITE); border -= 16; i--; code[i] = '\0'; bar1(border, cy-2, border+18, cy+30, COL_WHITE); }
            else if (i < max_chars && (('0'<=ch&&ch<='9')||('a'<=ch&&ch<='z')||('A'<=ch&&ch<='Z')||ch=='_'))
            {
                if ('A'<=ch&&ch<='Z') ch += 32;
                bar1(border, cy-2, border+18, cy+30, COL_WHITE);
                code[i++] = (char)ch; code[i] = '\0';
                Put_Asc16_Size(border, cy, 2, 2, (char)ch, COL_CYAN); delay(55);
                bar1(border, cy-2, border+18, cy+30, COL_WHITE);
                Put_Asc16_Size(border, cy, 2, 2, '*', COL_TEXT_DARK);
                border += 16;
            }
        }
        if ((MouseGet(&mouse) & 1) && !MouseIn(a1, b1, c1, d1)) break;
        bar1(border, cy-2, border+4, cy+30, COL_WHITE);
        for (k = 0; k < 45; k++) { delay(4); if (bioskey(1) || (MouseGet(&mouse) & 1)) break; }
    }
    bar1(border, cy-2, border+4, cy+30, COL_WHITE);
}
