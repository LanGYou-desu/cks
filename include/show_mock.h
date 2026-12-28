#ifndef SHOW_MOCK_H
#define SHOW_MOCK_H

void draw_trace(int robonum);
void watchMockin(int robonum, int speed, int *item);
void watchMockout(int robonum, int speed, int *item);
void quick_charge(ROHEAD *rohp);
void rehand(int flag, int *item);

#endif
