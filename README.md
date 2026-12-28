# CKS WMS v4.0 — 智能立体仓储管理与 AGV 调度仿真系统

基于 **Borland C++ 3.1 / DOSBox SVGA (1024×768 64K)** 的智能仓储管理系统全面重构与升级版本。

## 核心亮点

- **全新智能仓储 UI 设计语言**：米白工程纸底色 + 蓝图微点阵、深海蓝 2px 硬描边与零模糊像素阴影、3D 硬件按键风按钮、原创 AI 像素风等距智能仓库插画（完整保留中文 GBK 点阵字体渲染）。
- **WMS v4.0 真实业务升级**：
  - **30 库位可寻址立体库**（3 货架 × 2 层 × 5 列），含 SKU、批次、重量、保质期与入库时间戳，持久化保存至 `user\WMS.DAT`
  - **多策略出入库引擎**：最近空位优先 / `FIFO` 先进先出 / `FEFO` 先过期先出
  - **优先级工单队列**（紧急 / 普通 / 低）、一键智能补货、补货阈值与临期预警
  - **三模式实时监控**（库存视图 / 通道拥堵热力图 / 效期预警）+ 悬停库位详情检视 + 一键回充
  - **多算法调度对比实验室**（`64×48 BFS` vs 贪心绕行 vs 传统势场法）
  - **全链路审计日志与导出**：支持导出 `report\STOCK.CSV`、`report\AUDIT.CSV`、`report\REPORT.TXT` 与白板截图 `report\MAPSNAP.BMP`
- **64×48 栅格 BFS 寻路与防死锁**：多 AGV 协同避障、低电自动回充、速度档位控制（`1/2/3`）、暂停（`Space`）与重演轨迹。
- **安全账号系统**：Hex 安全编码加密（默认体验账号：`admin / admin`、`test / 123456`，支持游客免登录）。

## 性能优化成果（Pass 1 + Pass 2）

- **彻底消除按钮悬停全屏闪烁**：所有主要交互页（工单调度、算法对比、主菜单、报表审计、调度中心、登录/注册、指南、确认弹窗）均改为**单按钮局部重绘**（< 1 ms，零全屏闪动）
- **消除 2.36 MB `bg.bmp` 重复读盘**：替换为高速程序化微点阵背景 `SVGA_draw_dotgrid_bg()`
- **SVGA 底层加速**：全局页号缓存宏 `SVGA_SET_PAGE`、32 位 `bar1` / `Line1` 水平填充、行级换页 `Get_image` / `Put_image`、`Line_Thick` 快速绘制、16 行分块 `Readbmp64k`
- **字库与鼠标直写显存**：`ASC16` 常驻内存、`HZK16/HZ16/HZK24/HZK32S/HZK48K` 分槽哈希缓存 + 行级显存直写；鼠标光标改为行级显存直读写
- **寻路去浮点**：`motplan.c` 使用整数 `dist_sq` / `isqrt_long` 替代软件浮点 `sqrt()`，BFS 内循环使用位运算替代 16 位除法

### DOSBox 0.72 实测对比（`18.2 Hz clock()`，1 tick ≈ 54.9 ms）

| 页面 / 场景 | Pass 1 基线 | Pass 2 优化后 | 提升幅度 |
| --- | :---: | :---: | :---: |
| `login` | 3 ticks (~165 ms) | **1 tick (~55 ms)** | **3.0× 更快** |
| `order_ui` | 4 ticks (~220 ms) | **1–2 ticks (~55–110 ms)** | **2×–4× 更快** |
| `bench_ui` | 5 ticks (~275 ms) | **1 tick (~55 ms)** | **5.0× 更快** |
| `report_ui` | 5 ticks (~275 ms) | **1 tick (~55 ms)** | **5.0× 更快** |
| `main_menu` | 7 ticks (~385 ms) | **4 ticks (~220 ms)** | **1.75× 更快** |
| `welcome` | 8 ticks (~440 ms) | **7 ticks (~385 ms)** | **-12.5%** |
| `sim_3agv` 吞吐 | 12.87 steps/tick | **14.6–15.1 steps/tick** | **+15%~17%** |

## 直接运行（推荐）

前往本仓库 **Releases** 页面下载单文件绿色安装包 **`CKS-WMS-Setup.exe`**（约 7.8 MB，内置 DOSBox 0.72 运行时、完整字库与图集），双击安装即可开箱体验。

- 静默安装支持：`CKS-WMS-Setup.exe /S /D=目标路径`（可选 `/NOLINK`、`/RUN`）
- 内置一键卸载脚本 `uninstall.bat`

## 从源码编译（Borland C++ 3.1）

在 DOSBox 中挂载仓库目录到 `C:\cks` 后执行：

```bat
C:
cd \cks
MAKE -B -f CKS.MAK
output\CKS.EXE
```

> 所有 `src\*.c` 与 `include\*.h` 均保持 **GBK + CRLF** 编码以兼容 Borland C++ 3.1 与中文点阵字库。若在 `BC.EXE` IDE 内编译，请确保将 `SRC\WMS.C` 与 `SRC\WMS_UI.C` 加入项目列表。
