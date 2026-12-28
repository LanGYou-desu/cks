#ifndef MOCK_H
#define MOCK_H

int mock_menu(int *flag, int *robonum, int *item, ROHEAD *rohp, SHHEAD *shhp);
void draw_mock_menu(int *robonum, int *item);
void draw_hand(int *item);
void draw_mock_select(void);
void draw_selecter(void);
int judge_mock(int robonum, int *item);
int judge_itemnum(int *item);
int random_num(void);
SHNODE *find_shelf(int type, SHHEAD *hp);
void update_shelf(int type, SHHEAD *hp);
void setRobotPoint(Robot *robot, int id, int pointid);

#endif
