#include"allfunc.h"

OBS obs[7];
SHELFPOINT shelfpoint[3];
LIFT lift[4];
POINT point[12];

void init_map(void)
{
    init_obs();
    init_shelfpoint();
    init_lift();
    init_mappoint();
}

void init_obs(void)
{
    /* 占位（不参与障碍阻挡） */
    obs[0].x1 = 0;   obs[0].y1 = 0;   obs[0].x2 = 0;   obs[0].y2 = 0;
    /* 一类货架 */
    obs[1].x1 = 135; obs[1].y1 = 188; obs[1].x2 = 219; obs[1].y2 = 607;
    /* 二类货架 */
    obs[2].x1 = 471; obs[2].y1 = 188; obs[2].x2 = 555; obs[2].y2 = 607;
    /* 三类货架 */
    obs[3].x1 = 807; obs[3].y1 = 188; obs[3].x2 = 891; obs[3].y2 = 607;
    /* 充电站 */
    obs[4].x1 = 384; obs[4].y1 = 44;  obs[4].x2 = 640; obs[4].y2 = 104;
    /* 左上返回键保护区 */
    obs[5].x1 = 0;   obs[5].y1 = 0;   obs[5].x2 = 105; obs[5].y2 = 105;
    /* 出入口 */
    obs[6].x1 = 386; obs[6].y1 = 690; obs[6].x2 = 640; obs[6].y2 = 751;
}

void init_shelfpoint(void)
{
    shelfpoint[0].x = 177; shelfpoint[0].y = 231;
    shelfpoint[1].x = 512; shelfpoint[1].y = 231;
    shelfpoint[2].x = 848; shelfpoint[2].y = 231;
}

void init_lift(void)
{
    lift[0].x = 219; lift[0].y = 398;
    lift[1].x = 555; lift[1].y = 398;
    lift[2].x = 471; lift[2].y = 398;
    lift[3].x = 807; lift[3].y = 398;
}

void init_mappoint(void)
{
    /* 0: 机器人出生位前 */
    point[0].x = 331; point[0].y = 641;
    /* 1: 出入口左 */
    point[1].x = 427; point[1].y = 665;
    /* 2: 出入口右 */
    point[2].x = 600; point[2].y = 665;
    /* 3: 充电站左 */
    point[3].x = 427; point[3].y = 132;
    /* 4: 充电站右 */
    point[4].x = 600; point[4].y = 132;
    /* 5: 一号货架升降机停靠点 */
    point[5].x = 252; point[5].y = 398;
    /* 6: 二号货架左侧升降机停靠点 */
    point[6].x = 438; point[6].y = 398;
    /* 7: 二号货架右侧升降机停靠点 */
    point[7].x = 588; point[7].y = 398;
    /* 8: 三号货架升降机停靠点 */
    point[8].x = 774; point[8].y = 398;
    /* 9-11: 1-3号机器人出生位 */
    point[9].x  = 576; point[9].y  = 710;
    point[10].x = 512; point[10].y = 710;
    point[11].x = 448; point[11].y = 710;
}
