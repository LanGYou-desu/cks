#ifndef MOTPLAN_H
#define MOTPLAN_H

#define ATTRACT_GAIN      5.0f
#define REPULSE_GAIN     250.0f
#define SOCIAL_GAIN      125.0f
#define REPULSE_RANGE    100
#define SMOOTH_FACTOR     0.3f
#define RANDOM_ANGLE      1.5f
#define BORDER_REPULSE_GAIN 500.0
#define BORDER_RANGE         30

#define TARGET_RADIUS     12
#define CHARGE_RADIUS     28
#define DAMPING_FACTOR    0.2f

#define SCREEN_WIDTH    1024
#define SCREEN_HEIGHT    768
#define ROBOT_SIZE        50
#define STEP_BASE          8
#define CHARGE_POWER      30
#define STEP_POWER       0.04f
#define CHARGE_SPEED      4.0f
#define MAX_ROBOTS         3
#define HISTORY_SIZE       5
#define MAX_STEPS        900
#define IDLE_LIMIT       100
#define ESCAPE_ATTEMPTS    5

int checkCollision(int x, int y, int exclude_id);
int shouldTeleport(Robot* robot);
void calculateForces(Robot* robot, float* dx, float* dy);
void smoothPath(Robot* robot, float* dx, float* dy);
void moveTowards(Robot* robot, float dx, float dy);
void handleCharging(Robot* robot);
void mainLoop(int robonum);
void mainLoopEx(int robonum, int *aborted, int *step_delay_ms, int done_cnt, int total_cnt, int is_out);
void draw_planned_paths(Robot *robot);
long motplan_measure_bfs(int sx, int sy, int tx, int ty, int *out_turns);
void all_reach(void);
int allRobotsReached(void);
float distance(int x1, int y1, int x2, int y2);
float fminf(float a, float b);
float fmaxf(float a, float b);
double round(double r);

#endif
