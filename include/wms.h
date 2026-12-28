#ifndef WMS_H
#define WMS_H

/* 出入库调度策略 */
#define POL_NEAREST  0   /* 最近空位/最近货位优先（最小里程） */
#define POL_FIFO     1   /* 先进先出（优先出最早入库批次） */
#define POL_FEFO     2   /* 先过期先出（优先出剩余效期最短批次） */

/* 工单类型 / 优先级 / 状态 */
#define ORD_IN       0
#define ORD_OUT      1
#define PRIO_LOW     0
#define PRIO_NORM    1
#define PRIO_HIGH    2
#define ORD_PENDING  0
#define ORD_DONE     1
#define MAX_ORDERS   16

#define AUDIT_MAX    20
#define HEAT_W       64
#define HEAT_H       48

/* 单个立体库位记录（3座货架 x 2层 x 5列 = 30个独立可寻址库位） */
typedef struct {
    int occupied;           /* 0=空 1=占用 */
    char code[8];           /* 库位编码，如 A-1-1 */
    char sku[12];           /* SKU 编号，如 ELEC-101 */
    char batch[12];         /* 生产批次，如 B2612-01 */
    int weight_kg;          /* 单箱重量 (kg) */
    int shelf_life;         /* 剩余保质期 (天) */
    long in_tick;           /* 入库逻辑时间戳（FIFO 依据） */
} WMSBin;

/* 调度工单 */
typedef struct {
    int active;             /* 0=空槽 1=有效 */
    int id;                 /* 工单号 */
    int type;               /* ORD_IN / ORD_OUT */
    int category;           /* 0=A类(一类) 1=B类(二类) 2=C类(三类) */
    int qty;                /* 数量 (1..5) */
    int priority;           /* PRIO_LOW / PRIO_NORM / PRIO_HIGH */
    int status;             /* ORD_PENDING / ORD_DONE */
    char note[20];          /* 工单备注 */
} WMSOrder;

/* 调度算法对比测试结果 */
typedef struct {
    char name[20];
    long total_dist;
    long total_steps;
    float est_energy;
    int turns;
} BenchResult;

/* 全局 WMS 状态 */
extern WMSBin wms_bins[3][2][5];
extern WMSOrder wms_orders[MAX_ORDERS];
extern int wms_policy;
extern int wms_reorder_th[3];
extern long wms_clock;
extern int wms_next_ord_id;
extern int wms_batch_seq;
extern unsigned int wms_heat[HEAT_H][HEAT_W];
extern char wms_audit[AUDIT_MAX][72];
extern int wms_audit_cnt;
extern int wms_audit_head;
extern BenchResult wms_bench[3];
extern int wms_bench_ready;

/* 初始化 / 持久化 / 示例库 */
void wms_init(void);
void wms_seed_demo(void);
int wms_save(void);
int wms_load(void);
void wms_sync_stats(void);

/* 30 库位级入库 / 出库 / 统计 */
int wms_cat_stock(int cat);
int wms_cat_free(int cat);
int wms_total_stock(void);
int wms_low_stock_alerts(void);
int wms_expiring_count(int days_th);
int wms_putaway_bin(int cat, int *out_floor, int *out_bay, char *out_code);
int wms_pick_bin(int cat, int *out_floor, int *out_bay, char *out_code, int *out_weight);

/* 工单队列管理 */
int wms_add_order(int type, int cat, int qty, int prio, const char *note);
int wms_delete_order(int idx);
void wms_clear_done_orders(void);
int wms_pending_orders(void);
int wms_pick_next_order_idx(void);

/* 审计日志与 Excel CSV 导出 */
void wms_log(const char *action, const char *detail);
int wms_export_stock_csv(void);
int wms_export_audit_csv(void);

/* 热力图统计 */
void wms_heat_record(int x, int y);
void wms_heat_clear(void);
unsigned int wms_heat_max(void);

/* 真实调度算法对比测试 */
void wms_run_benchmark(int *item);

/* 策略名称 */
const char* wms_policy_name(int pol);

/* 新增 UI 页面入口 */
int wms_order_menu(int *flag, int *item, ROHEAD *rohp, SHHEAD *shhp);
void draw_wms_order_menu(int sel_idx, int hov);
int wms_bench_menu(int *flag, int *item);
void draw_wms_bench_menu(int hov);

#endif
