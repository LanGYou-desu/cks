#ifndef AUTO_IN_H
#define AUTO_IN_H

int auto_in(int *flag, int *item, ROHEAD *rohp, SHHEAD *shhp);
void draw_auto_in(ROHEAD *rohp);
void item_in(SHHEAD *hp, int type);
void path_in(Robot *robot, int robonum, int *item, SHHEAD *shhp);

#endif
