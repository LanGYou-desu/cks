#ifndef MOCK_HAND_H
#define MOCK_HAND_H

int mock_handin(int *flag, int *item);
int mock_handout(int *flag, int *item);
void draw_mock_hand(void);
void draw_hand_robot(int x, int y);
int isCollision(int rx1, int ry1, int rx2, int ry2, OBS obs);
int judge_obs(int x, int y);

#endif
