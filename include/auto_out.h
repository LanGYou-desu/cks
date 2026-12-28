#ifndef AUTO_OUT_H
#define AUTO_OUT_H

int auto_out(int *flag, int *item, ROHEAD *rohp, SHHEAD *shhp);
void draw_auto_out(ROHEAD *rohp);
void init_item(int *item, SHHEAD *shhp);
void item_out(SHHEAD *hp, int type);
void path_out(Robot *robot, int robonum, int *item, SHHEAD *shhp);

#endif
