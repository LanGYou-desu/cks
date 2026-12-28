#ifndef SHELF_H
#define SHELF_H

typedef struct {
    int type;
    int x;
    int y;
    int num;
    int item[2][5];
} SHELF;

typedef struct SHNODE {
    SHELF shelf;
    struct SHNODE *next;
} SHNODE;

typedef struct {
    SHNODE *head;
    int length;
} SHHEAD;

SHHEAD* init_shelflist(void);
SHHEAD* create_shelflist(SHHEAD* hp, int *item);
void reset_shelf(SHHEAD* hp, int *item);
void free_shelf(SHHEAD *shhp);

#endif
