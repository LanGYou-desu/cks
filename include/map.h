#ifndef MAP_H
#define MAP_H

#define ECLA 30
#define ECLB 32
#define IL 83

typedef struct {
    int x1;
    int y1;
    int x2;
    int y2;
} OBS;

typedef struct {
    int x;
    int y;
} SHELFPOINT;

typedef struct {
    int x;
    int y;
} LIFT;

typedef struct {
    int x;
    int y;
} POINT;

void init_map(void);
void init_obs(void);
void init_shelfpoint(void);
void init_lift(void);
void init_mappoint(void);

#endif
