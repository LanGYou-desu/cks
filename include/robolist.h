#ifndef ROBOLIST_H
#define ROBOLIST_H

#include <stdio.h>

typedef struct Robot {
    int id;
    int x, y;
    int tx, ty;
    int orig_tx, orig_ty;
    int prev_x, prev_y;
    int hist_dx[5];
    int hist_dy[5];
    int hist_index;
    int escape_count;
    int same_pos_count;
    float battery;
    int cargo_type;
    int reached;
    int state;
    FILE* logfile;
    struct Robot* next;
} Robot;

typedef struct {
    int id;
    int x;
    int y;
    int flag;
    float energy;
} ROBO;

typedef struct RONODE {
    ROBO robot;
    struct RONODE *next;
} RONODE;

typedef struct {
    RONODE *head;
    int length;
} ROHEAD;

ROHEAD* init_robolist(int robonum);
ROHEAD* create_robolist(ROHEAD* hp);
void traversal_robolist(ROHEAD* hp);
void free_robolist(ROHEAD* hp);
void turn_list(ROHEAD *hp, Robot *robot);
void turn_list_back(ROHEAD *hp, Robot *robot);
Robot* createRoboList(ROHEAD *hp);
void freeRoboList(Robot* head);
Robot* findRobot(Robot* head, int id);
void setTarget(Robot *p, int tx, int ty);

#endif
