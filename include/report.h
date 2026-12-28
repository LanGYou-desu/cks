#ifndef REPORT_H
#define REPORT_H

int report_menu(int *flag);
void draw_report_menu(int choose);
void draw_anime(void);
void draw_report(void);
void fill_blank(int choose);
void update_report(int robonum, int *item, Robot *robot, int type, int is_auto);
void download_report(void);

#endif
