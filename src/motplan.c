#include "allfunc.h"

Robot *robotlist = NULL;

#define GRID_CELL 16
#define GRID_W    64
#define GRID_H    48
#define GRID_N    (GRID_W * GRID_H)
#define MAX_WP    160

static unsigned char grid_base[GRID_H][GRID_W];
static int bfs_prev[GRID_N];
static int bfs_q[GRID_N];
static int grid_ready = 0;

static int wp_x[MAX_ROBOTS][MAX_WP];
static int wp_y[MAX_ROBOTS][MAX_WP];
static int wp_len[MAX_ROBOTS];
static int wp_idx[MAX_ROBOTS];
static int wp_tx[MAX_ROBOTS];
static int wp_ty[MAX_ROBOTS];

static void build_nav_grid(void)
{
    int gx, gy, cx, cy, i, pad = 26;
    for (gy = 0; gy < GRID_H; gy++)
    {
        cy = gy * GRID_CELL + GRID_CELL / 2;
        for (gx = 0; gx < GRID_W; gx++)
        {
            cx = gx * GRID_CELL + GRID_CELL / 2;
            if (cx < 130 || cx > 896 || cy < 28 || cy > 740)
            {
                grid_base[gy][gx] = 1; continue;
            }
            grid_base[gy][gx] = 0;
            for (i = 1; i <= 4; i++)
            {
                if (cx > obs[i].x1 - pad && cx < obs[i].x2 + pad &&
                    cy > obs[i].y1 - pad && cy < obs[i].y2 + pad)
                {
                    grid_base[gy][gx] = 1; break;
                }
            }
        }
    }
    grid_ready = 1;
}

static int find_free_cell(int *gx, int *gy)
{
    int r, dx, dy, nx, ny;
    if (*gx < 0) *gx = 0;
    if (*gx >= GRID_W) *gx = GRID_W - 1;
    if (*gy < 0) *gy = 0;
    if (*gy >= GRID_H) *gy = GRID_H - 1;
    if (grid_base[*gy][*gx] == 0) return 1;
    for (r = 1; r <= 6; r++)
        for (dy = -r; dy <= r; dy++)
            for (dx = -r; dx <= r; dx++)
            {
                nx = *gx + dx; ny = *gy + dy;
                if (nx >= 0 && nx < GRID_W && ny >= 0 && ny < GRID_H && grid_base[ny][nx] == 0)
                { *gx = nx; *gy = ny; return 1; }
            }
    return 0;
}

static int plan_bfs_path(int rslot, int sx, int sy, int tx, int ty, int avoid_id)
{
    int sgx = sx / GRID_CELL, sgy = sy / GRID_CELL;
    int tgx = tx / GRID_CELL, tgy = ty / GRID_CELL;
    int head = 0, tail = 0, start_idx, goal_idx, cur, cx, cy, nx, ny, nidx, d, i;
    int dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
    int tmp_x[MAX_WP], tmp_y[MAX_WP], cnt = 0;
    Robot *other;

    if (!grid_ready) build_nav_grid();
    find_free_cell(&sgx, &sgy);
    find_free_cell(&tgx, &tgy);
    start_idx = sgy * GRID_W + sgx;
    goal_idx  = tgy * GRID_W + tgx;

    memset(bfs_prev, 0xFF, sizeof(bfs_prev)); /* -1 未访问，-2 起点 */
    bfs_prev[start_idx] = -2;
    bfs_q[tail++] = start_idx;

    while (head < tail)
    {
        cur = bfs_q[head++];
        if (cur == goal_idx) break;
        cx = cur & 63; cy = cur >> 6;
        for (d = 0; d < 4; d++)
        {
            nx = cx + dirs[d][0]; ny = cy + dirs[d][1];
            if (nx < 0 || nx >= GRID_W || ny < 0 || ny >= GRID_H || grid_base[ny][nx]) continue;
            nidx = (ny << 6) | nx;
            if (bfs_prev[nidx] != -1) continue;
            if (avoid_id > 0 && nidx != goal_idx && nidx != start_idx)
            {
                int px = nx * GRID_CELL + GRID_CELL / 2, py = ny * GRID_CELL + GRID_CELL / 2, blocked = 0;
                other = robotlist;
                while (other != NULL)
                {
                    if (other->id != avoid_id && abs(other->x - px) < 40 && abs(other->y - py) < 40)
                    { blocked = 1; break; }
                    other = other->next;
                }
                if (blocked) continue;
            }
            bfs_prev[nidx] = cur;
            bfs_q[tail++] = nidx;
        }
    }

    if (bfs_prev[goal_idx] == -1)
    {
        if (avoid_id > 0) return plan_bfs_path(rslot, sx, sy, tx, ty, 0);
        wp_x[rslot][0] = tx; wp_y[rslot][0] = ty; wp_len[rslot] = 1; wp_idx[rslot] = 0;
        wp_tx[rslot] = tx; wp_ty[rslot] = ty;
        return 0;
    }

    cur = goal_idx;
    while (cur != -2 && cur != start_idx && cnt < MAX_WP - 2)
    {
        tmp_x[cnt] = (cur & 63) * GRID_CELL + (GRID_CELL >> 1);
        tmp_y[cnt] = (cur >> 6) * GRID_CELL + (GRID_CELL >> 1);
        cnt++; cur = bfs_prev[cur];
    }

    wp_len[rslot] = 0;
    for (i = cnt - 1; i >= 0; i--)
    {
        int px = tmp_x[i], py = tmp_y[i];
        if (wp_len[rslot] >= 2)
        {
            int x0 = wp_x[rslot][wp_len[rslot]-2], y0 = wp_y[rslot][wp_len[rslot]-2];
            int x1 = wp_x[rslot][wp_len[rslot]-1], y1 = wp_y[rslot][wp_len[rslot]-1];
            if ((x0 == x1 && x1 == px) || (y0 == y1 && y1 == py))
            { wp_x[rslot][wp_len[rslot]-1] = px; wp_y[rslot][wp_len[rslot]-1] = py; continue; }
        }
        wp_x[rslot][wp_len[rslot]] = px; wp_y[rslot][wp_len[rslot]] = py; wp_len[rslot]++;
    }
    if (wp_len[rslot] > 0) { wp_x[rslot][wp_len[rslot]-1] = tx; wp_y[rslot][wp_len[rslot]-1] = ty; }
    else { wp_x[rslot][0] = tx; wp_y[rslot][0] = ty; wp_len[rslot] = 1; }
    wp_idx[rslot] = 0; wp_tx[rslot] = tx; wp_ty[rslot] = ty;
    return 1;
}

/* 实测 64x48 BFS 路径总像素里程与拐弯数（供算法对比实验室调用） */
long motplan_measure_bfs(int sx, int sy, int tx, int ty, int *out_turns)
{
    int k, px, py;
    long total = 0L;
    if (!grid_ready) build_nav_grid();
    plan_bfs_path(0, sx, sy, tx, ty, 0);
    px = sx; py = sy;
    for (k = 0; k < wp_len[0]; k++)
    {
        total += (long)abs(wp_x[0][k] - px) + (long)abs(wp_y[0][k] - py);
        px = wp_x[0][k];
        py = wp_y[0][k];
    }
    if (out_turns != NULL)
        *out_turns = (wp_len[0] > 1) ? (wp_len[0] - 1) : 1;
    return total;
}

/* 拓展功能：在地图上预览规划出的最短路径拐点 */
void draw_planned_paths(Robot *robot)
{
    int targets[3][2];
    unsigned int cols[3];
    int i, k, slot;
    targets[0][0] = point[5].x; targets[0][1] = point[5].y;
    targets[1][0] = point[6].x; targets[1][1] = point[6].y;
    targets[2][0] = point[8].x; targets[2][1] = point[8].y;
    cols[0] = COL_DANGER; cols[1] = COL_CYAN; cols[2] = COL_SUCCESS;

    if (!grid_ready) build_nav_grid();
    for (i = 0; i < 3; i++)
    {
        int sx = point[9 + i].x, sy = point[9 + i].y;
        slot = i;
        plan_bfs_path(slot, sx, sy, targets[i][0], targets[i][1], 0);
        for (k = 0; k < wp_len[slot]; k++)
        {
            int px = (k == 0) ? sx : wp_x[slot][k - 1];
            int py = (k == 0) ? sy : wp_y[slot][k - 1];
            Line_Thick(px, py, wp_x[slot][k], wp_y[slot][k], 1, cols[i]);
            bar1(wp_x[slot][k] - 3, wp_y[slot][k] - 3, wp_x[slot][k] + 3, wp_y[slot][k] + 3, COL_PRIMARY);
        }
    }
    (void)robot;
    draw_toast(210, 4, 814, 38, "已预览 1-3 号 AGV 至各货架升降机最短路径", 0);
}

static int checkStaticObs(int x, int y)
{
    int left = x - ROBOT_SIZE/2, right = x + ROBOT_SIZE/2;
    int top = y - ROBOT_SIZE/2, bottom = y + ROBOT_SIZE/2, i;
    if (left < 104 || right > 920 || top < 4 || bottom > 764) return 1;
    for (i = 1; i <= 4; i++)
        if (right > obs[i].x1 && left < obs[i].x2 && bottom > obs[i].y1 && top < obs[i].y2) return 1;
    return 0;
}

int checkCollision(int x, int y, int exclude_id)
{
    Robot *cur;
    int min_sep;
    if (checkStaticObs(x, y)) return 1;
    cur = robotlist;
    while (cur != NULL)
    {
        if (cur->id != exclude_id)
        {
            min_sep = (cur->reached && cur->state == 0) ? 40 : 44;
            if (abs(cur->x - x) < min_sep && abs(cur->y - y) < min_sep) return 1;
        }
        cur = cur->next;
    }
    return 0;
}

static long dist_sq(int x1, int y1, int x2, int y2)
{
    long dx = (long)(x2 - x1);
    long dy = (long)(y2 - y1);
    return dx * dx + dy * dy;
}

static long isqrt_long(long n)
{
    long x, y;
    if (n <= 0L) return 0L;
    x = n;
    y = (x + 1L) >> 1;
    while (y < x)
    {
        x = y;
        y = (x + n / x) >> 1;
    }
    return x;
}

void calculateForces(Robot* robot, float* dx, float* dy)
{
    int slot = robot->id - 1, gx, gy;
    long vx, vy, d2, ilen;
    long reach_sq = (long)(STEP_BASE + 2) * (long)(STEP_BASE + 2);
    if (slot < 0 || slot >= MAX_ROBOTS) slot = 0;
    if (wp_len[slot] <= 0 || wp_tx[slot] != robot->tx || wp_ty[slot] != robot->ty)
        plan_bfs_path(slot, robot->x, robot->y, robot->tx, robot->ty, 0);
    while (wp_idx[slot] < wp_len[slot] - 1)
    {
        gx = wp_x[slot][wp_idx[slot]]; gy = wp_y[slot][wp_idx[slot]];
        if (dist_sq(robot->x, robot->y, gx, gy) <= reach_sq) wp_idx[slot]++;
        else break;
    }
    gx = wp_x[slot][wp_idx[slot]]; gy = wp_y[slot][wp_idx[slot]];
    vx = (long)(gx - robot->x); vy = (long)(gy - robot->y);
    d2 = vx * vx + vy * vy;
    if (d2 > 0L)
    {
        if (vy == 0L) { *dx = (vx > 0L) ? 1.0f : -1.0f; *dy = 0.0f; }
        else if (vx == 0L) { *dx = 0.0f; *dy = (vy > 0L) ? 1.0f : -1.0f; }
        else
        {
            ilen = isqrt_long(d2);
            if (ilen > 0L) { *dx = (float)vx / (float)ilen; *dy = (float)vy / (float)ilen; }
            else { *dx = 0.0f; *dy = 0.0f; }
        }
    }
    else { *dx = 0.0f; *dy = 0.0f; }
}

void smoothPath(Robot* r, float* dx, float* dy) { (void)r; (void)dx; (void)dy; }
int shouldTeleport(Robot* r)
{
    long reach_sq = (long)(STEP_BASE + 2) * (long)(STEP_BASE + 2);
    return dist_sq(r->x, r->y, r->tx, r->ty) <= reach_sq;
}

static float cargo_power_scale(int cargo_type)
{
    /* 空载 1.0x | A类(12kg) 1.25x | B类(24kg) 1.60x | C类(18kg) 1.40x */
    if (cargo_type == 1) return 1.25f;
    if (cargo_type == 2) return 1.60f;
    if (cargo_type == 3) return 1.40f;
    return 1.00f;
}

void moveTowards(Robot* robot, float dx, float dy)
{
    int slot = robot->id - 1, nx, ny, try_x, try_y;
    float dist, step, pcost = STEP_POWER * cargo_power_scale(robot->cargo_type);
    if (slot < 0 || slot >= MAX_ROBOTS) slot = 0;

    {
        long d2 = dist_sq(robot->x, robot->y, robot->tx, robot->ty);
        long reach_sq = (long)(STEP_BASE + 2) * (long)(STEP_BASE + 2);
        dist = (d2 <= reach_sq || d2 <= 400L) ? (float)isqrt_long(d2) : (float)(STEP_BASE + 3);
    }
    if (dist <= (float)(STEP_BASE + 2))
    {
        sim_total_dist += (long)dist;
        robot->prev_x = robot->x; robot->prev_y = robot->y;
        robot->x = robot->tx; robot->y = robot->ty;
        if (robot->state == 0) robot->reached = 1;
        robot->same_pos_count = 0;
        return;
    }

    step = (robot->state == 1) ? (float)(STEP_BASE + 2) : (float)STEP_BASE;
    if (dist < step) step = dist;
    nx = robot->x + (int)round(dx * step);
    ny = robot->y + (int)round(dy * step);
    robot->prev_x = robot->x; robot->prev_y = robot->y;

    if (!checkCollision(nx, ny, robot->id))
    {
        robot->x = nx; robot->y = ny;
        sim_total_dist += (long)step;
        robot->battery -= pcost;
        if (robot->battery < 5.0f) robot->battery = 5.0f;
        robot->same_pos_count = 0;
        return;
    }

    try_x = robot->x + (int)round(-dy * step);
    try_y = robot->y + (int)round(dx * step);
    if (!checkCollision(try_x, try_y, robot->id))
    {
        robot->x = try_x; robot->y = try_y;
        sim_total_dist += (long)step;
        robot->battery -= pcost;
        if (robot->battery < 5.0f) robot->battery = 5.0f;
        robot->same_pos_count++;
        if (robot->same_pos_count >= 5)
        {
            plan_bfs_path(slot, robot->x, robot->y, robot->tx, robot->ty, robot->id);
            robot->same_pos_count = 0;
        }
        return;
    }

    robot->same_pos_count++;
    if (robot->same_pos_count >= 4)
        plan_bfs_path(slot, robot->x, robot->y, robot->tx, robot->ty, robot->id);
    if (robot->same_pos_count >= 10 && !checkStaticObs(nx, ny))
    {
        robot->x = nx; robot->y = ny;
        sim_total_dist += (long)step;
        robot->battery -= pcost;
        if (robot->battery < 5.0f) robot->battery = 5.0f;
        robot->same_pos_count = 0;
    }
}

void handleCharging(Robot* robot)
{
    int charge_x = 512 + (robot->id - 2) * 64;
    int charge_y = 136;

    if (robot->reached && robot->state == 0) return;

    switch (robot->state)
    {
        case 0:
            if (robot->battery < (float)CHARGE_POWER)
            {
                robot->state = 1;
                robot->orig_tx = robot->tx; robot->orig_ty = robot->ty;
                robot->tx = charge_x; robot->ty = charge_y;
                robot->reached = 0;
                sim_charge_events++;
            }
            break;
        case 1:
            if (dist_sq(robot->x, robot->y, charge_x, charge_y) <= 324L)
            {
                robot->state = 2;
                robot->prev_x = robot->x; robot->prev_y = robot->y;
                robot->x = charge_x; robot->y = charge_y;
            }
            break;
        case 2:
            robot->battery += CHARGE_SPEED;
            if (robot->battery >= 100.0f)
            {
                robot->battery = 100.0f;
                robot->state = 0;
                robot->tx = robot->orig_tx; robot->ty = robot->orig_ty;
                robot->reached = 0;
            }
            break;
    }
}

static int hud_last_done = -1, hud_last_tot = -1, hud_last_out = -1;
static int hud_last_pause = -1, hud_last_spd = -1, hud_last_bhash = -1;

static void draw_sim_hud_force(int done_cnt, int total_cnt, int is_out, int paused, int force)
{
    char buf[48];
    Robot *r;
    int idx = 0, bhash = 0;

    r = robotlist;
    while (r != NULL)
    {
        bhash = bhash * 131 + (int)r->battery * 4 + r->state;
        r = r->next;
    }
    if (!force && done_cnt == hud_last_done && total_cnt == hud_last_tot &&
        is_out == hud_last_out && paused == hud_last_pause &&
        sim_speed_level == hud_last_spd && bhash == hud_last_bhash)
        return;

    hud_last_done = done_cnt; hud_last_tot = total_cnt;
    hud_last_out = is_out; hud_last_pause = paused;
    hud_last_spd = sim_speed_level; hud_last_bhash = bhash;

    draw_card(112, 8, 366, 98, 3, COL_WHITE, COL_BORDER);
    bar1(114, 10, 364, 34, paused ? COL_WARN : COL_CYAN_SOFT);
    Line1(112, 34, 366, 34, COL_BORDER);
    if (paused)
        prt_hz16_asc16_size(122, 14, 1, 1, "已暂停 (Space继续)", COL_TEXT_DARK, "HZK\\HZK16");
    else
    {
        sprintf(buf, "%s [%dx]", is_out ? "自动出库中" : "自动入库中",
                sim_speed_level == 3 ? 4 : sim_speed_level);
        prt_hz16_asc16_size(122, 14, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    }

    sprintf(buf, "进度: %d/%d  步数:%ld", done_cnt, total_cnt, sim_total_steps);
    prt_hz16_asc16_size(122, 42, 1, 1, buf, COL_TEXT_DARK, "HZK\\HZK16");
    draw_progress_bar(122, 68, 230, 16, total_cnt > 0 ? (done_cnt * 100 / total_cnt) : 100,
                      is_out ? COL_SKY : COL_PRIMARY);

    draw_card(658, 8, 914, 98, 3, COL_WHITE, COL_BORDER);
    r = robotlist;
    while (r != NULL && idx < 3)
    {
        int ry = 18 + idx * 26, bat = (int)r->battery;
        unsigned int col = (r->state == 2) ? COL_SKY : (bat < 30 ? COL_DANGER : COL_SUCCESS);
        sprintf(buf, "R%d:%3d%%", r->id, bat);
        put_asc16_size(668, ry + 2, 1, 1, buf, COL_TEXT_DARK);
        draw_progress_bar(736, ry + 3, 164, 12, bat, col);
        r = r->next; idx++;
    }
}

void mainLoopEx(int robonum, int *aborted, int *step_delay_ms, int done_cnt, int total_cnt, int is_out)
{
    int steps = 0, idle_steps = 0, i, any_moved, reached_count, paused = 0, key;
    float dx, dy;
    Robot *current;
    int frame_delay;

    if (!grid_ready) build_nav_grid();
    for (i = 0; i < MAX_ROBOTS; i++)
    { wp_len[i] = 0; wp_idx[i] = 0; wp_tx[i] = -1; wp_ty[i] = -1; }

    draw_sim_hud_force(done_cnt, total_cnt, is_out, 0, 1);

    while (steps++ < MAX_STEPS && !allRobotsReached())
    {
        if (kbhit())
        {
            key = getch();
            if (key == 0x1B) { if (aborted != NULL) *aborted = 1; break; }
            else if (key == '1') sim_speed_level = 1;
            else if (key == '2') sim_speed_level = 2;
            else if (key == '3') sim_speed_level = 3;
            else if (key == ' ')
            {
                paused = !paused;
                draw_sim_hud_force(done_cnt, total_cnt, is_out, paused, 1);
                while (paused)
                {
                    if (kbhit())
                    {
                        key = getch();
                        if (key == ' ') { paused = 0; draw_sim_hud_force(done_cnt, total_cnt, is_out, 0, 0); }
                        else if (key == 0x1B) { paused = 0; if (aborted != NULL) *aborted = 1; break; }
                    }
                    delay(20);
                }
                if (aborted != NULL && *aborted) break;
            }
        }

        frame_delay = (sim_speed_level == 3) ? 1 : (sim_speed_level == 2 ? 4 : 10);
        if (step_delay_ms != NULL) *step_delay_ms = frame_delay;

        current = robotlist;
        while (current != NULL)
        {
            restore_map_rect(current->x - 27, current->y - 27, current->x + 27, current->y + 27, 0, 1);
            current = current->next;
        }

        current = robotlist; any_moved = 0; reached_count = 0;
        sim_total_steps++;
        while (current != NULL)
        {
            int ox = current->x, oy = current->y;
            if (!current->reached || current->state != 0)
            {
                if (current->state != 2) { calculateForces(current, &dx, &dy); moveTowards(current, dx, dy); }
                handleCharging(current);
            }
            if (current->x != ox || current->y != oy) { any_moved = 1; wms_heat_record(current->x, current->y); }
            else if (current->state == 2) any_moved = 1;
            if (current->state == 0 && current->reached) reached_count++;
            if (current->logfile != NULL)
                fprintf(current->logfile, "%d,%d,%d\n", current->x, current->y, current->cargo_type);
            current = current->next;
        }

        current = robotlist;
        while (current != NULL)
        {
            draw_robot_ex(current->x, current->y, current->cargo_type,
                          current->id, (int)current->battery, current->state);
            current = current->next;
        }

        if ((steps & 15) == 0) draw_sim_hud_force(done_cnt, total_cnt, is_out, 0, 0);

        if (reached_count >= robonum) { all_reach(); break; }
        if (!any_moved && ++idle_steps > IDLE_LIMIT)
        {
            current = robotlist;
            while (current != NULL)
            {
                restore_map_rect(current->x - 27, current->y - 27, current->x + 27, current->y + 27, 0, 1);
                current->x = current->tx; current->y = current->ty; current->reached = 1;
                draw_robot_ex(current->x, current->y, current->cargo_type,
                              current->id, (int)current->battery, current->state);
                if (current->logfile != NULL)
                    fprintf(current->logfile, "%d,%d,%d\n", current->x, current->y, current->cargo_type);
                current = current->next;
            }
            all_reach(); break;
        }
        delay(frame_delay);
    }
    draw_sim_hud_force(done_cnt, total_cnt, is_out, 0, 0);
}

void mainLoop(int robonum)
{
    int aborted = 0, delay_ms = 6;
    mainLoopEx(robonum, &aborted, &delay_ms, 0, 1, 0);
}

void all_reach(void)
{
    Robot *c = robotlist;
    while (c != NULL) { c->reached = 0; c->state = 0; c = c->next; }
}

int allRobotsReached(void)
{
    Robot *c = robotlist;
    while (c != NULL) { if (!c->reached || c->state != 0) return 0; c = c->next; }
    return 1;
}

float distance(int x1, int y1, int x2, int y2)
{
    return (float)isqrt_long(dist_sq(x1, y1, x2, y2));
}

float fminf(float a, float b) { return a < b ? a : b; }
float fmaxf(float a, float b) { return a > b ? a : b; }
double round(double r) { return (r > 0.0) ? floor(r + 0.5) : ceil(r - 0.5); }
