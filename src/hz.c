#include "hz.h"

/* 高速内存字库缓存 + 行级显存直写：ASC16 全量常驻(4KB)，HZK16 64槽，HZK24 16槽 */
static unsigned char g_asc16_ram[4096];
static int g_asc16_loaded = 0;

static FILE *g_hzk16_fp = NULL;
static char g_hzk16_name[32] = "";
static unsigned long g_hzk16_key[64];
static unsigned char g_hzk16_cache[64][32];

static FILE *g_hzk24_fp = NULL;
static char g_hzk24_name[32] = "";
static unsigned long g_hzk24_key[16];
static unsigned char g_hzk24_cache[16][72];

static const unsigned char g_mask[8] = {0x80,0x40,0x20,0x10,0x08,0x04,0x02,0x01};
static unsigned int far * const g_vram = (unsigned int far *)0xa0000000L;

void close_font_caches(void)
{
    if (g_hzk16_fp != NULL) { fclose(g_hzk16_fp); g_hzk16_fp = NULL; g_hzk16_name[0] = '\0'; }
    if (g_hzk24_fp != NULL) { fclose(g_hzk24_fp); g_hzk24_fp = NULL; g_hzk24_name[0] = '\0'; }
    close_ghz_caches();
}

static void ensure_asc16(void)
{
    FILE *fp;
    if (g_asc16_loaded) return;
    fp = fopen("HZK\\ASC16", "rb");
    if (fp == NULL) fp = fopen("hzk\\ASC16", "rb");
    if (fp == NULL)
    {
        CloseSVGA();
        printf("Can't open ASC16!\n");
        exit(1);
    }
    fread(g_asc16_ram, 1, 4096, fp);
    fclose(fp);
    g_asc16_loaded = 1;
}

static unsigned char *get_hzk16_ptr(const char *name, unsigned char qh, unsigned char wh)
{
    unsigned long offset = (94UL * (unsigned long)(qh - 1) + (unsigned long)(wh - 1)) * 32UL;
    unsigned int slot = (unsigned int)((qh * 31U + wh) & 63U);

    if (g_hzk16_fp == NULL || stricmp(g_hzk16_name, name) != 0)
    {
        if (g_hzk16_fp != NULL) fclose(g_hzk16_fp);
        g_hzk16_fp = fopen(name, "rb");
        if (g_hzk16_fp == NULL)
        {
            CloseSVGA();
            printf("Can't open %s!\n", name);
            exit(1);
        }
        strncpy(g_hzk16_name, name, 31);
        g_hzk16_name[31] = '\0';
        memset(g_hzk16_key, 0, sizeof(g_hzk16_key));
    }

    if (g_hzk16_key[slot] != offset + 1UL)
    {
        fseek(g_hzk16_fp, (long)offset, SEEK_SET);
        fread(g_hzk16_cache[slot], 32, 1, g_hzk16_fp);
        g_hzk16_key[slot] = offset + 1UL;
    }
    return g_hzk16_cache[slot];
}

static unsigned char *get_hzk24_ptr(const char *name, unsigned char qh, unsigned char wh)
{
    unsigned long offset = (94UL * (unsigned long)(qh - 1) + (unsigned long)(wh - 1)) * 72UL;
    unsigned int slot = (unsigned int)((qh * 17U + wh) & 15U);

    if (g_hzk24_fp == NULL || stricmp(g_hzk24_name, name) != 0)
    {
        if (g_hzk24_fp != NULL) fclose(g_hzk24_fp);
        g_hzk24_fp = fopen(name, "rb");
        if (g_hzk24_fp == NULL)
        {
            CloseSVGA();
            printf("Can't open %s!\n", name);
            exit(1);
        }
        strncpy(g_hzk24_name, name, 31);
        g_hzk24_name[31] = '\0';
        memset(g_hzk24_key, 0, sizeof(g_hzk24_key));
    }

    if (g_hzk24_key[slot] != offset + 1UL)
    {
        fseek(g_hzk24_fp, (long)offset, SEEK_SET);
        fread(g_hzk24_cache[slot], 72, 1, g_hzk24_fp);
        g_hzk24_key[slot] = offset + 1UL;
    }
    return g_hzk24_cache[slot];
}

static void blit_row8(int x, int py, unsigned char bits, unsigned int color)
{
    int j;
    unsigned int far *row;
    if (!bits || py < 0 || py >= SCR_HEIGHT) return;
    SVGA_SET_PAGE((unsigned char)(py >> 5));
    row = g_vram + (unsigned int)((py & 31) << 10) + x;
    if (x >= 0 && x + 8 <= SCR_WIDTH)
    {
        if (bits & 0x80) row[0] = color;
        if (bits & 0x40) row[1] = color;
        if (bits & 0x20) row[2] = color;
        if (bits & 0x10) row[3] = color;
        if (bits & 0x08) row[4] = color;
        if (bits & 0x04) row[5] = color;
        if (bits & 0x02) row[6] = color;
        if (bits & 0x01) row[7] = color;
    }
    else
    {
        for (j = 0; j < 8; j++)
            if ((bits & g_mask[j]) && x + j >= 0 && x + j < SCR_WIDTH)
                row[j] = color;
    }
}

static void blit_row16(int x, int py, unsigned char b0, unsigned char b1, unsigned int color)
{
    if (py < 0 || py >= SCR_HEIGHT) return;
    if (b0) blit_row8(x, py, b0, color);
    if (b1) blit_row8(x + 8, py, b1, color);
}

void prt_hz16(int x, int y, char *s, unsigned int color, char *name)
{
    unsigned char *buf;
    int i;
    while (*s)
    {
        buf = get_hzk16_ptr(name, (unsigned char)(s[0] - 160), (unsigned char)(s[1] - 160));
        for (i = 0; i < 16; i++)
            blit_row16(x, y + i, buf[i * 2], buf[i * 2 + 1], color);
        x += 16;
        s += 2;
    }
}

void prt_hz24(int x, int y, char *s, unsigned int color, char *name)
{
    unsigned char *buf;
    int i, k;
    while (*s)
    {
        buf = get_hzk24_ptr(name, (unsigned char)(s[0] - 160), (unsigned char)(s[1] - 160));
        for (i = 0; i < 24; i++)
        {
            int py = y + i;
            if (py < 0 || py >= SCR_HEIGHT) continue;
            for (k = 0; k < 3; k++)
                blit_row8(x + k * 8, py, buf[i * 3 + k], color);
        }
        s += 2;
        x += 24;
    }
}

void prt_hz24d(int x, int y, char *s, unsigned int color, char *name)
{
    prt_hz24(x, y, s, color, name);
}

void Read_Asc16(char key, unsigned char *buffer)
{
    ensure_asc16();
    memcpy(buffer, g_asc16_ram + ((unsigned int)(unsigned char)key << 4), 16);
}

void prt_asc16(int x, int y, char *s, unsigned int color)
{
    unsigned char *gl;
    int i;
    ensure_asc16();
    while (*s)
    {
        gl = g_asc16_ram + ((unsigned int)(unsigned char)(*s) << 4);
        for (i = 0; i < 16; i++)
            if (gl[i]) blit_row8(x, y + i, gl[i], color);
        s++;
        x += 10;
    }
}

void prt_asc16_ch(int x, int y, char s, unsigned int color)
{
    unsigned char *gl;
    int i;
    ensure_asc16();
    gl = g_asc16_ram + ((unsigned int)(unsigned char)s << 4);
    for (i = 0; i < 16; i++)
        if (gl[i]) blit_row8(x, y + i, gl[i], color);
}

void Put_Asc16(int x, int y, char key, unsigned int color)
{
    prt_asc16_ch(x, y, key, color);
}

void Put_Asc16_Size(int x, int y, int xsize, int ysize, char key, unsigned int color)
{
    unsigned char *gl;
    int i, j, m, n;
    ensure_asc16();
    gl = g_asc16_ram + ((unsigned int)(unsigned char)key << 4);
    if (xsize == 1 && ysize == 1)
    {
        for (i = 0; i < 16; i++)
            if (gl[i]) blit_row8(x + 1, y + 1 + i, gl[i], color);
    }
    else
    {
        for (i = 0; i < 16; i++)
        {
            unsigned char row = gl[i];
            if (!row) continue;
            for (j = 0; j < 8; j++)
                if (row & g_mask[j])
                    for (m = 1; m <= ysize; m++)
                        for (n = 1; n <= xsize; n++)
                            Putpixel64k(x + j * xsize + n, y + m + i * ysize, color);
        }
    }
}

void put_asc16_size(int x, int y, int xsize, int ysize, char *s, unsigned int color)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        Put_Asc16_Size(x + i * xsize * 8, y, xsize, ysize, s[i], color);
}

void put_asc16_number_size(int x, int y, int xsize, int ysize, int n, unsigned int color)
{
    char s[16];
    itoa(n, s, 10);
    put_asc16_size(x, y, xsize, ysize, s, color);
}

void put_asc16_number_size_coverd(int x, int y, int xsize, int ysize, int l, int n, unsigned int color)
{
    char s[16];
    int i;
    itoa(n, s, 10);
    for (i = 0; i < l; i++)
        Line1(x + i, y, x + i, y + 16 * ysize, Getpixel64k(x + i, y - 1));
    put_asc16_size(x, y, xsize, ysize, s, color);
}

void prt_hz16_size(int x, int y, int xsize, int ysize, char *s, unsigned int color, char *name)
{
    unsigned char *buf;
    int i, j, m, n;
    while (*s != 0)
    {
        buf = get_hzk16_ptr(name, (unsigned char)(s[0] - 160), (unsigned char)(s[1] - 160));
        if (xsize == 1 && ysize == 1)
        {
            for (i = 0; i < 16; i++)
                blit_row16(x, y + i, buf[i * 2], buf[i * 2 + 1], color);
        }
        else
        {
            for (i = 0; i < 16; i++)
                for (j = 0; j < 16; j++)
                    if (g_mask[j & 7] & buf[i * 2 + (j >> 3)])
                        for (m = 0; m < xsize; m++)
                            for (n = 0; n < ysize; n++)
                                Putpixel64k(x + j * xsize + m, y + i * ysize + n, color);
        }
        x += 16 * xsize;
        s += 2;
    }
}

void prt_hz16_asc16_size(int x, int y, int xsize, int ysize, char *s, unsigned int color, char *name)
{
    unsigned char *gl, *buf;
    int i, j, m, n;
    ensure_asc16();

    while (*s != 0)
    {
        if ((*s & 0x80) == 0)
        {
            gl = g_asc16_ram + ((unsigned int)(unsigned char)(*s) << 4);
            if (xsize == 1 && ysize == 1)
            {
                for (i = 0; i < 16; i++)
                    if (gl[i]) blit_row8(x, y + 2 + i, gl[i], color);
            }
            else
            {
                for (i = 0; i < 16; i++)
                {
                    unsigned char row = gl[i];
                    if (!row) continue;
                    for (j = 0; j < 8; j++)
                        if (row & g_mask[j])
                            for (m = 0; m < xsize; m++)
                                for (n = 0; n < ysize; n++)
                                    Putpixel64k(x + j * xsize + m, y + 2 * ysize + i * ysize + n, color);
                }
            }
            x += 8 * xsize;
            s++;
        }
        else
        {
            buf = get_hzk16_ptr(name, (unsigned char)(s[0] - 160), (unsigned char)(s[1] - 160));
            if (xsize == 1 && ysize == 1)
            {
                for (i = 0; i < 16; i++)
                    blit_row16(x, y + i, buf[i * 2], buf[i * 2 + 1], color);
            }
            else
            {
                for (i = 0; i < 16; i++)
                    for (j = 0; j < 16; j++)
                        if (g_mask[j & 7] & buf[i * 2 + (j >> 3)])
                            for (m = 0; m < xsize; m++)
                                for (n = 0; n < ysize; n++)
                                    Putpixel64k(x + j * xsize + m, y + i * ysize + n, color);
            }
            x += 16 * xsize;
            s += 2;
        }
    }
}

void prt_hz24_asc32(int x, int y, char *s, unsigned int color, char *name)
{
    unsigned char *gl, *buf;
    int i, j, k, m, n;
    ensure_asc16();

    while (*s != 0)
    {
        if ((*s & 0x80) == 0)
        {
            gl = g_asc16_ram + ((unsigned int)(unsigned char)(*s) << 4);
            for (i = 0; i < 16; i++)
            {
                unsigned char row = gl[i];
                if (!row) continue;
                for (j = 0; j < 8; j++)
                    if (row & g_mask[j])
                        for (m = 0; m < 2; m++)
                            for (n = 0; n < 2; n++)
                                Putpixel64k(x + j * 2 + m, y - 2 + i * 2 + n, color);
            }
            x += 16;
            s++;
        }
        else
        {
            buf = get_hzk24_ptr(name, (unsigned char)(s[0] - 160), (unsigned char)(s[1] - 160));
            for (i = 0; i < 24; i++)
            {
                int py = y + i;
                if (py < 0 || py >= SCR_HEIGHT) continue;
                for (k = 0; k < 3; k++)
                    blit_row8(x + k * 8, py, buf[i * 3 + k], color);
            }
            x += 24;
            s += 2;
        }
    }
}

void RMB(int x, int y, int xsize, int ysize, unsigned color)
{
    int i, j, m, n;
    static const char rmb[24][12] = {
        {0,0,0,0,0,0,0,0,0,0,0,0},{1,1,1,1,1,0,0,0,1,1,1,1},
        {0,1,1,0,0,0,0,0,0,1,1,0},{0,1,1,0,0,0,0,0,0,1,0,0},
        {0,0,1,1,0,0,0,0,1,1,0,0},{0,0,0,1,0,0,0,0,1,0,0,0},
        {0,0,0,1,1,0,0,1,1,0,0,0},{0,0,0,0,1,1,1,1,0,0,0,0},
        {0,0,0,0,0,1,1,0,0,0,0,0},{1,1,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,1,1,0,0,0,0,0},{0,0,0,0,0,1,1,0,0,0,0,0},
        {0,0,0,0,0,1,1,0,0,0,0,0},{0,0,0,0,0,1,1,0,0,0,0,0},
        {0,0,0,0,0,1,1,0,0,0,0,0},{1,1,1,1,1,1,1,1,1,1,1,1},
        {0,0,0,0,0,1,1,0,0,0,0,0},{0,0,0,0,0,1,1,0,0,0,0,0},
        {0,0,0,0,0,1,1,0,0,0,0,0},{0,0,0,0,0,1,1,0,0,0,0,0},
        {0,0,0,0,0,1,1,0,0,0,0,0},{0,0,0,1,1,1,1,1,1,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,0},{0,0,0,0,0,0,0,0,0,0,0,0}
    };
    for (i = 0; i < 24; i++)
        for (j = 0; j < 12; j++)
            if (rmb[i][j])
                for (m = 0; m < xsize; m++)
                    for (n = 0; n < ysize; n++)
                        Putpixel64k(x + j * xsize + m, y + i * ysize + n, color);
}
