#ifndef DRAW_H
#define DRAW_H

/* LanGYou Archive (Summer Coast Pixel UI) RGB565 配色体系 */
#define COL_WHITE        0xFFFF  /* --panel 暖奶白 */
#define COL_BLACK        0x1128  /* 深海墨蓝黑 */
#define COL_BG_LIGHT     0xFFDE  /* --paper 暖象牙纸感底 */
#define COL_BG_CANVAS    0xF7BE  /* 仓库清爽海岸浅底 */
#define COL_GRID_LINE    0xDF5D  /* 细腻网格线 */
#define COL_SIDEBAR      0xFFFF  /* 顶部/侧栏暖奶白 */
#define COL_SIDEBAR_HOV  0xDF9F  /* --tint 淡天青悬停 */
#define COL_SIDEBAR_ACT  0xDF9F  /* 选中项天青底 */
#define COL_SIDEBAR_LINE 0x21CA  /* --rim 2px 硬朗描边 */
#define COL_NAVY         0x21AA  /* --ink 深海蓝灰主字色 */
#define COL_PRIMARY      0xFE6A  /* --pop 招牌暖金黄 CTA */
#define COL_PRIMARY_HOV  0xFF10  /* 金黄高亮悬停 */
#define COL_PRIMARY_DARK 0xDCE4  /* 金黄 3D 按键底面阴影 */
#define COL_CYAN         0x1332  /* --link 海洋青蓝强调色 */
#define COL_CYAN_SOFT    0xDF9F  /* --tint 淡天青公告底 */
#define COL_SKY          0x763F  /* --sky 夏日海岸晴空蓝 */
#define COL_SUCCESS      0x4653  /* 薄荷翡翠绿 */
#define COL_SUCCESS_DARK 0x24AD  /* 深翡翠绿 */
#define COL_SUCCESS_BG   0xDFBD  /* 淡薄荷底 */
#define COL_WARN         0xFE6A  /* 琥珀金提示 */
#define COL_WARN_BG      0xFFBA  /* 暖奶油提示底 */
#define COL_DANGER       0xF30E  /* 珊瑚玫红 */
#define COL_DANGER_HOV   0xFC32  /* 浅珊瑚悬停 */
#define COL_DANGER_BG    0xFF3D  /* 淡珊瑚底 */
#define COL_TEXT_DARK    0x21AA  /* --ink 深海蓝灰主文字 */
#define COL_TEXT_SUB     0x530F  /* --shade 冷石板次要文字 */
#define COL_BORDER       0x21CA  /* --rim 标志性硬描边 */
#define COL_BORDER_SOFT  0xBE5A  /* 柔和内部分隔线 */
#define COL_SHADOW       0xB639  /* 硬偏移像素阴影 */
#define COL_SHADOW_DARK  0x198A  /* 深海硬偏移按钮阴影 */
#define COL_SHELF_BG     0xFFFF  /* 货架格奶白底 */
#define COL_SHELF_FRAME  0x21CA  /* 货架硬朗深蓝框 */
#define COL_CARGO1       0xFE6A  /* 一类货：暖金黄 */
#define COL_CARGO1_TOP   0xDCE4  /* 一类二层 */
#define COL_CARGO2       0x4653  /* 二类货：薄荷绿 */
#define COL_CARGO2_TOP   0x24AD  /* 二类二层 */
#define COL_CARGO3       0xF435  /* 三类货：樱玫粉 */
#define COL_CARGO3_TOP   0xC28F  /* 三类二层 */
#define COL_ROBOT_BODY   0x328E  /* AGV 深海蓝底盘 */
#define COL_ROBOT_TRIM   0x763F  /* AGV 晴空蓝光带 */
#define COL_ROBOT_DARK   0x198A  /* AGV 外框与轮胎 */

void draw_round_rect(int x1, int y1, int x2, int y2, int r, unsigned int color);
void draw_round_border(int x1, int y1, int x2, int y2, int r, unsigned int color);
void draw_card(int x1, int y1, int x2, int y2, int r, unsigned int bg, unsigned int border);
void draw_ui_btn(int x1, int y1, int x2, int y2, int r, unsigned int bg, unsigned int border);
void draw_pill_btn(int x1, int y1, int x2, int y2, unsigned int bg, unsigned int border, int hover);
void draw_toast(int x1, int y1, int x2, int y2, char *msg, int type);
void draw_progress_bar(int x, int y, int w, int h, int percent, unsigned int fill_col);
void draw_pixel_sailboat_small(int x, int y);

void draw_commoninput(int x, int y, int len, char *s);
void draw_input_box(int x1, int y1, int x2, int y2, int focused);
void put_inputline(int x, int y, int len);
void draw_button(int x1, int y1, int x2, int y2);
void draw_return_comfirm(int i);
int confirm_dialog(int type);
void show_gb(int x, int y);
void draw_showbox(int x, int y);

void draw_robot(int x, int y, int flag);
void draw_robot_ex(int x, int y, int flag, int id, int battery, int state);
void draw_item(int x, int y, int type, int floor, int flag);

void draw_warehouse_map(int show_labels, int clear_dock);
void restore_map_rect(int x1, int y1, int x2, int y2, int show_labels, int clear_dock);
int export_screen_bmp(int x1, int y1, int x2, int y2, const char *filepath);

void draw_mainselector(void);
void draw_dotgrid_bg(void);
void draw_sidebar(int active_idx);
void draw_sidebar_item(int idx, int active, int hover);
int update_sidebar_hover(int active_idx, int *prev_hover);

#endif
