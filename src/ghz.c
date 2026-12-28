#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SVGA.h>
#include <hz.h>
#include <ghz.h>
#include "mouse.h"

/* ³Ö¾Ã¾ä±ú + ·Ö×ÖºÅ¹þÏ£»º´æ + ÐÐ¼¶ÏÔ´æÖ±Ð´ */
static FILE *g_fp16 = NULL, *g_fp24 = NULL, *g_fp32 = NULL, *g_fp48 = NULL;

static unsigned long g_k16[32];
static unsigned char g_c16[32][32];
static unsigned long g_k24[32];
static unsigned char g_c24[32][72];
static unsigned long g_k32[16];
static unsigned char g_c32[16][128];
static unsigned long g_k48[8];
static unsigned char g_c48[8][288];

static const unsigned char g_gmask[8] = {0x80,0x40,0x20,0x10,0x08,0x04,0x02,0x01};
static unsigned int far * const g_gvram = (unsigned int far *)0xa0000000L;

void close_ghz_caches(void)
{
    if (g_fp16 != NULL) { fclose(g_fp16); g_fp16 = NULL; }
    if (g_fp24 != NULL) { fclose(g_fp24); g_fp24 = NULL; }
    if (g_fp32 != NULL) { fclose(g_fp32); g_fp32 = NULL; }
    if (g_fp48 != NULL) { fclose(g_fp48); g_fp48 = NULL; }
}

static FILE* open_once(FILE **slot, const char *path)
{
    if (*slot == NULL)
    {
        *slot = fopen(path, "rb");
        if (*slot == NULL)
        {
            CloseSVGA();
            printf("The hzk can't open: %s\n", path);
            exit(1);
        }
    }
    return *slot;
}

static void gblit_bytes(int x, int py, const unsigned char *row_bytes, int nbytes, unsigned int color)
{
    int b, j;
    unsigned int far *row;
    if (py < 0 || py >= SCR_HEIGHT) return;
    SVGA_SET_PAGE((unsigned char)(py >> 5));
    row = g_gvram + (unsigned int)((py & 31) << 10) + x;
    if (x >= 0 && x + nbytes * 8 <= SCR_WIDTH)
    {
        for (b = 0; b < nbytes; b++)
        {
            unsigned char v = row_bytes[b];
            if (!v) continue;
            if (v & 0x80) row[b * 8 + 0] = color;
            if (v & 0x40) row[b * 8 + 1] = color;
            if (v & 0x20) row[b * 8 + 2] = color;
            if (v & 0x10) row[b * 8 + 3] = color;
            if (v & 0x08) row[b * 8 + 4] = color;
            if (v & 0x04) row[b * 8 + 5] = color;
            if (v & 0x02) row[b * 8 + 6] = color;
            if (v & 0x01) row[b * 8 + 7] = color;
        }
    }
    else
    {
        for (b = 0; b < nbytes; b++)
        {
            unsigned char v = row_bytes[b];
            if (!v) continue;
            for (j = 0; j < 8; j++)
            {
                int px = x + b * 8 + j;
                if ((v & g_gmask[j]) && px >= 0 && px < SCR_WIDTH)
                    row[b * 8 + j] = color;
            }
        }
    }
}

void puthz(int x, int y, char *s, int flag, int part, int color)
{
    int y0 = y, x0 = x, i;
    unsigned char quma, weima;
    unsigned long offset;
    unsigned int cs;
    unsigned char *ptr;

    if (flag == 16)
    {
        FILE *fp = open_once(&g_fp16, "HZK\\HZ16");
        while (*s != '\0')
        {
            while (x < 1024 - 16 && *s != '\0')
            {
                quma = (unsigned char)(s[0] - 0xa0);
                weima = (unsigned char)(s[1] - 0xa0);
                offset = (94UL * (quma - 1) + (weima - 1)) * 32UL;
                cs = (unsigned int)((quma * 19U + weima) & 31U);
                if (g_k16[cs] != offset + 1UL)
                {
                    fseek(fp, (long)offset, SEEK_SET);
                    fread(g_c16[cs], 32, 1, fp);
                    g_k16[cs] = offset + 1UL;
                }
                ptr = g_c16[cs];
                for (i = 0; i < 16; i++)
                    gblit_bytes(x, y0 + i, ptr + i * 2, 2, color);
                x += part; s += 2;
            }
            x = x0; y0 += 26;
        }
    }
    else if (flag == 24)
    {
        FILE *fp = open_once(&g_fp24, "HZK\\Hzk24k");
        while (*s != '\0')
        {
            while (x < 1024 - 24 && *s != '\0')
            {
                quma = (unsigned char)(s[0] - 0xa0);
                weima = (unsigned char)(s[1] - 0xa0);
                offset = (94UL * (quma - 1) + (weima - 1)) * 72UL;
                cs = (unsigned int)((quma * 17U + weima) & 31U);
                if (g_k24[cs] != offset + 1UL)
                {
                    fseek(fp, (long)offset, SEEK_SET);
                    fread(g_c24[cs], 72, 1, fp);
                    g_k24[cs] = offset + 1UL;
                }
                ptr = g_c24[cs];
                for (i = 0; i < 24; i++)
                    gblit_bytes(x, y0 + i, ptr + i * 3, 3, color);
                x += part; s += 2;
            }
            x = x0; y0 += 34;
        }
    }
    else if (flag == 32)
    {
        FILE *fp = open_once(&g_fp32, "HZK\\HZK32S");
        while (*s != '\0')
        {
            while (x < 1024 - 32 && *s != '\0')
            {
                quma = (unsigned char)(s[0] - 0xa0);
                weima = (unsigned char)(s[1] - 0xa0);
                offset = (94UL * (quma - 1) + (weima - 1)) * 128UL;
                cs = (unsigned int)((quma * 13U + weima) & 15U);
                if (g_k32[cs] != offset + 1UL)
                {
                    fseek(fp, (long)offset, SEEK_SET);
                    fread(g_c32[cs], 128, 1, fp);
                    g_k32[cs] = offset + 1UL;
                }
                ptr = g_c32[cs];
                for (i = 0; i < 32; i++)
                    gblit_bytes(x, y0 + i, ptr + i * 4, 4, color);
                x += part; s += 2;
            }
            x = x0; y0 += 42;
        }
    }
    else if (flag == 48)
    {
        FILE *fp = open_once(&g_fp48, "HZK\\Hzk48k");
        while (*s != '\0')
        {
            while (x < 1024 - 48 && *s != '\0')
            {
                quma = (unsigned char)(s[0] - 0xa0);
                weima = (unsigned char)(s[1] - 0xa0);
                offset = (94UL * (quma - 1) + (weima - 1)) * 288UL;
                cs = (unsigned int)((quma * 7U + weima) & 7U);
                if (g_k48[cs] != offset + 1UL)
                {
                    fseek(fp, (long)offset, SEEK_SET);
                    fread(g_c48[cs], 288, 1, fp);
                    g_k48[cs] = offset + 1UL;
                }
                ptr = g_c48[cs];
                for (i = 0; i < 48; i++)
                    gblit_bytes(x, y0 + i, ptr + i * 6, 6, color);
                x += part; s += 2;
            }
            x = x0; y0 += 58;
        }
    }
}

void puthz_coverd(int x, int y, char *s, int n, int flag, int part, int color)
{
    int i;
    for (i = 0; i < part * n; i++)
        Line1(x + i, y, x + i, y + flag + 1, Getpixel64k(x + i, y - 1));
    puthz(x, y, s, flag, part, color);
}

void puthz_coverd2(int x, int y, char *s, int n, int flag, int part, int color, int backcolor)
{
    bar1(x, y, x + part * n, y + flag + 1, backcolor);
    puthz(x, y, s, flag, part, color);
}
