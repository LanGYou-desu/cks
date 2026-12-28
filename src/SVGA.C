#include "SVGA.h"
#include <stdio.h>
#include <dos.h>
#include <stdlib.h>
#include <alloc.h>
#include <ghz.h>
#include "mouse.h"
/**************************************
   SVGA的功能号ax说明
   0x4f00  读SVGA卡信息
   0x4f01  读显示模式信息
   0x4f02  设置显示模式
   0x4f03  读当前显示模式
   0x4f04  存储或恢复SVGA的视频状态
   0x4f05  控制内存页区域切换
   0x4f06  设置或读取逻辑扫描线宽度
   0x4f07  设置或读取视频内存与屏幕的初始对应位置
   0x4f08  设置或读取DAC各原色有效位数
   SVGA显示模式号bx：
		模式号		分辨率		颜色数		颜色位定义
		0x101		640*480		256				-
		0x103		800*600		256				-
		0x104		1024*768	16				-
		0x105		1024*768	256				-
		0x110		640*480		32K			1:5:5:5
		0x111		640*480		64K			5:6:5
		0x112		640*480		16.8M		8:8:8
		0x113		800*600		32K			1:5:5:5
		0x114		800*600		64K			5:6:5
		0x115		800*600		16.8M		8:8:8
		0x116		1024*768	32K			1:5:5:5
		0x117		1024*768	64K			5:6:5
		0x118		1024*768	16.8M		8:8:8
**************************************************/
void SetSVGA256(void)
{
	/*****************************************************
	在dos.h中REGS的定义如下：
	struct WORDREGS
	{
		unsigned int ax, bx, cx, dx, si, di, cflag, flags;
	};
	
	struct BYTEREGS
	{
		unsigned char al, ah, bl, bh, cl, ch, dl, dh;
	};
	
	union REGS
	{
		struct WORDREGS x;
		struct BYTEREGS h;
	};
	这样al对应ax的低八位，ah对应ax的高八位，以此类推。
	调用时需要查表决定各入口参数取值,获取返回值表示的信息。
	*****************************************************/
	union REGS graph_regs;
	
	/*设置VESA VBE模式的功能号*/
	graph_regs.x.ax = 0x4f02;
	graph_regs.x.bx = 0x105;
	int86(0x10, &graph_regs, &graph_regs);
	
	/*ax != 0x004f意味着初始化失败，输出错误信息见上,下同*/
	if (graph_regs.x.ax != 0x004f)
	{
		printf("Error in setting SVGA mode!\nError code:0x%x\n", graph_regs.x.ax);
		delay(5000);
		exit(1);
	}
	svga_cur_page = 255;
}

/**********************************************************
Function：		SetSVGA64k

Description：	SVGA显示模式设置函数，设为0x117

Calls：			int86
				delay
				printf
				exit

Called By：		AutoSimulate
				HandOperate
				
Input：			None

Output：		错误信息

Return：		None				
Others：		None
**********************************************************/
void SetSVGA64k(void)
{
	/*REGS联合体见上*/
	union REGS graph_regs;
	
	/*设置VESA VBE模式的功能号*/
	graph_regs.x.ax = 0x4f02;
	graph_regs.x.bx = 0x117;
	int86(0x10, &graph_regs, &graph_regs);
	
	/*ax != 0x004f意味着初始化失败，输出错误信息见上,下同*/
	if (graph_regs.x.ax != 0x004f)
	{
		printf("Error in setting SVGA mode!\nError code:0x%x\n", graph_regs.x.ax);
		delay(5000);
		exit(1);
	}
	svga_cur_page = 255;
}

/**********************************************************
Function：		GetSVGA

Description：	获取SVGA显示模式号bx。摘录常用的模式号如下：
				模式号		分辨率		颜色数		颜色位定义
				0x101		640*480		256				-
				0x103		800*600		256				-
				0x104		1024*768	16				-
				0x105		1024*768	256				-
				0x110		640*480		32K			1:5:5:5
				0x111		640*480		64K			5:6:5
				0x112		640*480		16.8M		8:8:8
				0x113		800*600		32K			1:5:5:5
				0x114		800*600		64K			5:6:5
				0x115		800*600		16.8M		8:8:8
				0x116		1024*768	32K			1:5:5:5
				0x117		1024*768	64K			5:6:5
				0x118		1024*768	16.8M		8:8:8

Calls：			int86
				delay
				printf
				exit

Called By：		Unknown
Input：			None

Output：		初始化失败时会屏幕输出错误号。

Return：		unsigned int graph_regs.x.bx	显示模式号

Others：		None
**********************************************************/
unsigned int GetSVGA(void)
{
	/*REGS联合体见上*/
	union REGS graph_regs;
	
	/*获取当前VESA VBE模式的功能号*/
	graph_regs.x.ax = 0x4f03;
	int86(0x10, &graph_regs, &graph_regs);
	
	/*显示错误信息*/
	if (graph_regs.x.ax != 0x004f)
	{
		printf("Error in getting SVGA mode!\nError code:0x%x\n", graph_regs.x.ax);
		delay(5000);
		exit(1);
	}
	
	return graph_regs.x.bx;
}

/**********************************************************
Function：		Selectpage

Description：	带判断功能的换页函数，解决读写显存时跨段寻址问题

Calls：			int86

Called By：		Putpixel256
				Putpixel64k
				Xorpixel
				Horizline
				Getpixel64k
				
Input：			register char page		需要换到的页面号

Output：		None
Return：		None
Others：		None
**********************************************************/
unsigned char svga_cur_page = 255;

void Selectpage(register char page)
{
	unsigned char pg = (unsigned char)page;
	union REGS graph_regs;
	if (pg == svga_cur_page) return;
	svga_cur_page = pg;
	graph_regs.x.ax = 0x4f05;
	graph_regs.x.bx = 0;
	graph_regs.x.dx = pg;
	int86(0x10, &graph_regs, &graph_regs);
}

/**********************************************************
Function：		Putpixel256

Description：	画点函数，其他画图函数的基础，仅适用于0x105模式！

Calls：			Selectpage

Called By：		Putbmp256
				Line
				Circle
				
Input：			int x					像素横坐标，从左到右增加，0为最小值（屏幕参考系）
				int y					像素纵坐标，从上到下增加，0为最小值（屏幕参考系）
				unsigned char color		颜色数，共有256种

Output：		在屏幕上画指定颜色的点

Return：		None
Others：		None
**********************************************************/
void Putpixel256(int x, int y, unsigned char color)
{
	/*显存指针常量，指向显存首地址，指针本身不允许修改*/
	unsigned char far * const video_buffer = (unsigned char far *)0xa0000000L;
	
	/*要切换的页面号*/
	unsigned char new_page;
	
	/*对应显存地址偏移量*/
	unsigned long int page;
	
	/*判断点是否在屏幕范围内，不在就退出*/
	if(x < 0 || x > (SCR_WIDTH - 1) || y < 0 || y > (SCR_HEIGHT - 1))
	{
		return;
	}
	
	/*计算显存地址偏移量和对应的页面号，做换页操作*/
	page = ((unsigned long int)y << 10) + x;
	new_page = page >> 16;	/*64k个点一换页，除以64k的替代算法*/
	Selectpage(new_page);
	
	/*向显存写入颜色，对应点画出*/
	video_buffer[page] = color;	
}

/**********************************************************
Function：		Putpixel64k

Description：	画点函数，其他画图函数的基础，仅适用于0x117模式！

Calls：			Selectpage

Called By：		Putbmp64k
				MousePutBk
				MouseDraw
				
Input：			int x					像素横坐标，从左到右增加，0为最小值（屏幕参考系）
				int y					像素纵坐标，从上到下增加，0为最小值（屏幕参考系）
				unsigned int color		颜色数，共有64k种

Output：		在屏幕上画指定颜色的点

Return：		None
Others：		None
**********************************************************/
void Putpixel64k(int x, int y, unsigned int color)
{
	unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
	unsigned char new_page;
	unsigned int offset;
	if (x < 0 || x >= SCR_WIDTH || y < 0 || y >= SCR_HEIGHT)
	{
		return;
	}
	new_page = (unsigned char)(y >> 5);
	offset = (unsigned int)(((y & 31) << 10) + x);
	SVGA_SET_PAGE(new_page);
	video_buffer[offset] = color;
}

/**********************************************************
Function：		Putbmp256

Description：	8位非压缩bmp图定位显示函数。
				只支持8位非压缩bmp图，宽度像素最大允许为1024！
				其余bmp类型均不支持！
				仅在0x105模式下使用！
				为了简化，没有设置文件类型检测功能检测功能，请勿读入不合要求的文件！
				此函数适合在不换位面条件下读取大型图片。
				虽然能设置了读取颜色表功能，并能兼容实际使用颜色表数不足最大数的图片，
				但统一要求使用Windows默认颜色表，否则影响其他图片显示！

Calls：			Putpixel256

				fseek
				fread
				fclose
				outportb
				malloc
				free

Called By：		AutoSimulate
				HandOperate
				
Input：			int x		图片左上角的横坐标（屏幕参考系）
				int y		图片左上角的纵坐标（屏幕参考系）
				const char * path	bmp图片路径

Output：		屏幕上显示图片

Return：		0	显示成功
				-1	显示失败
				
Others：		None
**********************************************************/
int Readbmp256(int x, int y, const char * path)
{
	/*指向图片文件的文件指针*/
	FILE * fpbmp;
	
	/*bmp颜色表结构指针*/
	RGBQUAD * pclr, *clr;
	
	/*行像素缓存指针*/
	unsigned char * buffer;
	
	/*实际使用的颜色表中的颜色数*/
	unsigned long int clr_used;
	
	/*图片的宽度、高度、一行像素所占字节数（含补齐空字节）*/
	long int width, height, linebytes;
	
	/*循环变量*/
	int i, j;
	
	/*图片位深*/
	unsigned int bit;
	
	/*压缩类型数*/
	unsigned long int compression;
	
	/*打开文件*/
	if ((fpbmp = fopen(path, "rb")) == NULL)
	{
		return -1;
	}
	
	/*读取位深*/
	fseek(fpbmp, 28L, 0);
	fread(&bit, 2, 1, fpbmp);
	
	/*非8位图则退出*/
	if (bit != 8U)
	{
		return -1;
	}
	
	/*读取压缩类型*/
	fseek(fpbmp, 30L, 0);
	fread(&compression, 4, 1, fpbmp);
	
	/*采用压缩算法则退出*/
	if (compression != 0UL)
	{
		return -1;
	}
	
	/*读取宽度、高度*/
	fseek(fpbmp, 18L, 0);
	fread(&width, 4, 1, fpbmp);
	fread(&height, 4, 1, fpbmp);
	
	/*宽度超限则退出*/
	if (width > SCR_WIDTH)
	{
		return -1;
	}

	/*计算一行像素占字节数，包括补齐的空字节*/
	linebytes = width % 4;
	
	if(!linebytes)
	{
		linebytes = width;
	}
	else
	{
		linebytes = width + 4 - linebytes;
	}
	
	/*读取实际使用的颜色表中的颜色数*/
	fseek(fpbmp, 46L, 0);
	fread(&clr_used, 4, 1, fpbmp);
	
	/*若颜色数为0，则使用了2的bit次方种颜色*/
	if (clr_used == 0L)
	{
		clr_used = 1U << bit;
	}
	
	/*开辟颜色表动态储存空间*/
	if ((clr = (RGBQUAD *)malloc(4L * clr_used)) == 0)
	{
		return -1;
	}
	
	/*颜色表工作指针初始化*/
	pclr = clr;
	
	/*读取颜色表*/
	fseek(fpbmp, 54L, 0);
	
	if ((fread((unsigned char *)pclr, 4L * clr_used, 1, fpbmp)) != 1)
	{
		return -1;
	}
	
	/*按照颜色表设置颜色寄存器值*/
	for (i = 0; i < clr_used; i++, pclr++) 
	{
		outportb(0x3c8, i);				/*设置要改变的颜色号*/
		outportb(0x3c9, pclr->r >> 2);
		outportb(0x3c9, pclr->g >> 2);
		outportb(0x3c9, pclr->b >> 2);
	}
	
	free(clr);
	
	/*开辟行像素数据动态储存空间*/
	if ((buffer = (unsigned char *)malloc(linebytes)) == 0)
	{
		return -1;
	}
	
	/*行扫描形式读取图片数据并显示*/
	fseek(fpbmp, 54L + 4L * clr_used, 0);
	for (i = height - 1; i > -1; i--)
	{
		fread(buffer, linebytes, 1, fpbmp);	/*读取一行像素数据*/
		
		for (j = 0; j < width; j++)
		{
			Putpixel256(j + x, i + y, buffer[j]);
		}
	}
	
	free(buffer);	
	fclose(fpbmp);
	
	return 0;	
}

/*********************************************************
Function：		Readbmp64k

Description：	24位非压缩bmp图定位显示函数。
				只支持24位非压缩bmp图，宽度像素最大允许为1024！
				其余bmp类型均不支持！
				仅在0x117模式下使用！
				为了简化，没有设置文件类型检测功能检测功能，请勿读入不合要求的文件！

Calls：			Putpixel64k

				fseek
				fread
				fclose
				outportb
				malloc
				free

Called By：		AutoSimulate
				HandOperate
				Menu
				
Input：			int x		图片左上角的横坐标（屏幕参考系）
				int y		图片左上角的纵坐标（屏幕参考系）
				const char * path	bmp图片路径

Output：		屏幕上显示图片

Return：		0	显示成功
				-1	显示失败
				
Others：		None
**********************************************************/
int Readbmp64k(int x, int y, const char * path)
{
	FILE * fpbmp;
	unsigned char far * chunk;
	unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
	long int width, height, linebytes;
	int i, j, row_y, start_j, end_j, rows_per_chunk, left_rows, r_in_chunk, k;
	unsigned int bit, offset;
	unsigned char pg, cur_pg = 255;
	unsigned long int compression;
	COLORS24 far * rowptr;

	if ((fpbmp = fopen(path, "rb")) == NULL) return -1;
	fseek(fpbmp, 28L, 0);
	fread(&bit, 2, 1, fpbmp);
	if (bit != 24U) { fclose(fpbmp); return -1; }
	fseek(fpbmp, 30L, 0);
	fread(&compression, 4, 1, fpbmp);
	if (compression != 0UL) { fclose(fpbmp); return -1; }
	fseek(fpbmp, 18L, 0);
	fread(&width, 4, 1, fpbmp);
	fread(&height, 4, 1, fpbmp);
	if (width <= 0 || width > SCR_WIDTH || height <= 0) { fclose(fpbmp); return -1; }

	linebytes = (3 * width) % 4;
	linebytes = (!linebytes) ? (3 * width) : (3 * width + 4 - linebytes);

	rows_per_chunk = 16;
	chunk = (unsigned char far *)farmalloc((unsigned long)linebytes * (unsigned long)rows_per_chunk);
	if (chunk == NULL)
	{
		rows_per_chunk = 8;
		chunk = (unsigned char far *)farmalloc((unsigned long)linebytes * (unsigned long)rows_per_chunk);
	}
	if (chunk == NULL)
	{
		rows_per_chunk = 1;
		chunk = (unsigned char far *)farmalloc((unsigned long)linebytes);
		if (chunk == NULL) { fclose(fpbmp); return -1; }
	}

	start_j = (x < 0) ? -x : 0;
	end_j = (x + (int)width > SCR_WIDTH) ? (SCR_WIDTH - x) : (int)width;

	fseek(fpbmp, 54L, 0);
	i = (int)height - 1;
	while (i >= 0)
	{
		left_rows = (i + 1 < rows_per_chunk) ? (i + 1) : rows_per_chunk;
		/* DOS 批量读取多行像素，减少 8 倍 int 21h 磁盘中断开销 */
		fread(chunk, (size_t)((long)linebytes * (long)left_rows), 1, fpbmp);
		for (r_in_chunk = 0; r_in_chunk < left_rows; r_in_chunk++)
		{
			row_y = i - r_in_chunk + y;
			if (row_y < 0 || row_y >= SCR_HEIGHT) continue;
			pg = (unsigned char)(row_y >> 5);
			if (pg != cur_pg) { SVGA_SET_PAGE(pg); cur_pg = pg; }
			offset = (unsigned int)(((row_y & 31) << 10) + x + start_j);
			rowptr = (COLORS24 far *)(chunk + (long)r_in_chunk * linebytes);
			for (j = start_j, k = offset; j < end_j; j++, k++)
			{
				video_buffer[k] =
					((((unsigned int)(rowptr[j].R >> 3)) << 11)
					| (((unsigned int)(rowptr[j].G >> 2)) << 5)
					| ((unsigned int)(rowptr[j].B >> 3)));
			}
		}
		i -= left_rows;
	}

	farfree(chunk);
	fclose(fpbmp);
	return 0;
}

/**********************************************************
Function：		Xorpixel

Description：	按位异或画点函数

Calls：			Selectpage

Called By：		XorCarBmp
				
Input：			int x					像素横坐标，从左到右增加，0为最小值（屏幕参考系）
				int y					像素纵坐标，从上到下增加，0为最小值（屏幕参考系）
				unsigned char color		颜色数，共有256种

Output：		在屏幕上画异或点

Return：		None
Others：		None
**********************************************************/
void Xorpixel(int x, int y, unsigned char color)
{
	/*显存指针常量，指向显存首地址，指针本身不允许修改*/
	unsigned char far * const video_buffer = (unsigned char far *)0xa0000000L;
	
	/*要切换的页面号*/
	unsigned char new_page;
	
	/*对应显存地址偏移量*/
	unsigned long int page;
	
	/*判断点是否在屏幕范围内，不在就退出*/
	if(x < 0 || x > (SCR_WIDTH - 1) || y < 0 || y > (SCR_HEIGHT - 1))
	{
		return;
	}
	
	/*计算显存地址偏移量和对应的页面号，做换页操作*/
	page = ((unsigned long int)y << 10) + x;
	new_page = page >> 16;
	Selectpage(new_page);
	
	/*按位异或方式向显存写入颜色，对应点画出*/
	video_buffer[page] ^= color;	
}

/***8位显示模式下划线***/
void Line(int x1, int y1, int x2, int y2, unsigned char color)
{
	int i, t;
	if (x1 == x2)
	{
		if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
		for (i = y1; i <= y2; i++)
			Putpixel256(x1, i, color);
	}
	else if (y1 == y2)
	{
		if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
		for (i = x1; i <= x2; i++)
			Putpixel256(i, y1, color);
	}
}
/***24位显示模式下高速水平/竖直线***/
void Line1(int x1, int y1, int x2, int y2, unsigned int color)
{
	int i, t, count, pairs;
	unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
	unsigned int far *p;
	unsigned long far *p32;
	unsigned long col32;
	unsigned char pg, cur_pg = 255;
	unsigned int offset;
	if (y1 == y2)
	{
		if (y1 < 0 || y1 >= SCR_HEIGHT) return;
		if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
		if (x1 < 0) x1 = 0;
		if (x2 >= SCR_WIDTH) x2 = SCR_WIDTH - 1;
		if (x1 > x2) return;
		SVGA_SET_PAGE((unsigned char)(y1 >> 5));
		p = video_buffer + (unsigned int)(((y1 & 31) << 10) + x1);
		count = x2 - x1 + 1;
		if (x1 & 1) { *p++ = color; count--; }
		pairs = count >> 1;
		col32 = ((unsigned long)color << 16) | (unsigned long)color;
		p32 = (unsigned long far *)p;
		while (pairs--) *p32++ = col32;
		if (count & 1) *((unsigned int far *)p32) = color;
	}
	else if (x1 == x2)
	{
		if (x1 < 0 || x1 >= SCR_WIDTH) return;
		if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
		if (y1 < 0) y1 = 0;
		if (y2 >= SCR_HEIGHT) y2 = SCR_HEIGHT - 1;
		offset = (unsigned int)(((y1 & 31) << 10) + x1);
		for (i = y1; i <= y2; i++)
		{
			pg = (unsigned char)(i >> 5);
			if (pg != cur_pg)
			{
				SVGA_SET_PAGE(pg);
				cur_pg = pg;
				offset = (unsigned int)(((i & 31) << 10) + x1);
			}
			video_buffer[offset] = color;
			offset += 1024;
		}
	}
}

void Line2(int x1, int y1, int x2, int y2, unsigned int color)
{
	int	dx, dy;			/*直线x、y坐标差值*/
	int dx2, dy2;		/*加快运算速度的中间值*/
	int xinc, yinc;		/*判断想、y增加方向的符号值*/
	int d, dxy;			/*决策变量*/
	/*计算坐标差值和中间变量*/
	dx = abs(x2 - x1);
	dx2 = dx << 1;
	dy = abs(y2 - y1);
	dy2 = dy << 1;
	
	/*判断直线x坐标增加方向*/
	if (x2 > x1)
	{
		xinc = 1;
	}
	
	/*如果是竖直线*/
	else if (x2 == x1)
	{
		/*y坐标排序*/
		if (y1 > y2)
		{
			dx = y1;
			y1 = y2;
			y2 = dx;
		}
		
		/*画竖直线*/
		for (dx = y1; dx <= y2; dx++)
		{
			Putpixel64k(x1, dx, color);
		}
		
		return;
	}
	
	else
	{
		xinc = -1;
	}
	
	/*判断直线y坐标增加方向*/
	if (y2 > y1)
	{
		yinc = 1;
	}
	
	/*如果是水平线*/
	else if (y2 == y1)
	{
		Line1(x1, y1, x2, y1, color);		
		return;
	}
	
	else
	{
		yinc = -1;
	}
	
	/*******************************
	以下运用Bresenham算法生成直线。
	该算法是得到公认的成熟的快速算法。
	具体细节略去。
	*******************************/
	Putpixel64k(x1, y1, color);
	
	if (dx >= dy)
	{
		d = dy2 - dx;
		dxy = dy2 - dx2;
		
		while (dx--)
		{
			if (d <= 0)
			{
				d += dy2;
			}
			
			else
			{
				d += dxy;
				y1 += yinc;
			}
			
			x1 += xinc;
			Putpixel64k(x1, y1, color);
		}
	}
	
	else
	{
		d = dx2 - dy;
		dxy = dx2 - dy2;
		
		while (dy--)
		{
			if (d <= 0)
			{
				d += dx2;
			}
			
			else
			{
				d += dxy;
				x1 += xinc;
			}
			
			y1 += yinc;
			Putpixel64k(x1, y1, color);
		}
	}
}

/***24位显示模式下划粗直线***/
void Line3(int x1, int y1, int x2, int y2, int radius,unsigned int color)
{
	int i;
	int dx,dy;
	if(x1>x2)    //解决x,y大小顺序问题
	{
		dx=x1;
		x1=x2;
		x2=dx;
	}
	if(y1>y2)
	{
		dy=y1;
		y1=y2;
		y2=dy;
	}
	(void)i;
	if (x1 == x2)
	{
		bar1(x1 - radius, y1, x1 + radius, y2, color);
	}
	else if (y1 == y2)
	{
		bar1(x1, y1 - radius, x2, y1 + radius, color);
	}
}

static void stamp_thick_pt(int x, int y, int r, unsigned int color)
{
	if (r <= 0) { Putpixel64k(x, y, color); return; }
	if (r == 1)
	{
		Line1(x - 1, y, x + 1, y, color);
		Putpixel64k(x, y - 1, color);
		Putpixel64k(x, y + 1, color);
		return;
	}
	Circlefill(x, y, r, color);
}

void Line_Thick(int x1, int y1, int x2, int y2, int radius,unsigned int color)
{
	int	dx, dy;			/*直线x、y坐标差值*/
	int dx2, dy2;		/*加快运算速度的中间值*/
	int xinc, yinc;		/*判断x、y增加方向的符号值*/
	int d, dxy;			/*决策变量*/
	
	/*计算坐标差值和中间变量*/
	dx = abs(x2 - x1);
	dx2 = dx << 1;
	dy = abs(y2 - y1);
	dy2 = dy << 1;
	
	/*判断直线x坐标增加方向*/
	if (x2 > x1)
	{
		xinc = 1;
	}
	
	/*如果是竖直线*/
	else if (x2 == x1)
	{
		/*y坐标排序*/
		if (y1 > y2)
		{
			dx = y1;
			y1 = y2;
			y2 = dx;
		}
		
		/*高速竖直粗线*/
		bar1(x1 - radius, y1, x1 + radius, y2, color);
		return;
	}
	
	else
	{
		xinc = -1;
	}
	
	/*判断直线y坐标增加方向*/
	if (y2 > y1)
	{
		yinc = 1;
	}
	
	/*如果是水平线*/
	else if (y2 == y1)
	{
		Line3(x1, y1, x2, y1,radius, color);		
		return;
	}
	
	else
	{
		yinc = -1;
	}
	
	/*******************************
	以下运用Bresenham算法生成直线。
	该算法是得到公认的成熟的快速算法。
	具体细节略去。
	*******************************/
	stamp_thick_pt(x1, y1, radius, color);
	
	if (dx >= dy)
	{
		d = dy2 - dx;
		dxy = dy2 - dx2;
		
		while (dx--)
		{
			if (d <= 0)
			{
				d += dy2;
			}
			
			else
			{
				d += dxy;
				y1 += yinc;
			}
			
			x1 += xinc;
			stamp_thick_pt(x1, y1, radius, color);
		}
	}
	
	else
	{
		d = dx2 - dy;
		dxy = dx2 - dy2;
		
		while (dy--)
		{
			if (d <= 0)
			{
				d += dx2;
			}
			
			else
			{
				d += dxy;
				x1 += xinc;
			}
			
			y1 += yinc;
			stamp_thick_pt(x1, y1, radius, color);
		}
	}
}

/***8位显示模式下画矩形***/
void Bar(int x1, int y1, int x2, int y2, unsigned int color)
{
	int i,j;
	for(j=y1;j<=y2;j++)
	{
		Line(x1,j,x2,j,color);
	}
}
/***24位显示模式下高速画矩形***/
void bar1(int x1, int y1, int x2, int y2, unsigned int color)
{
	int y, t, count, pairs;
	unsigned char pg, cur_pg = 255;
	unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
	unsigned int far *p;
	unsigned long far *p32;
	unsigned long col32 = ((unsigned long)color << 16) | (unsigned long)color;
	if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
	if (y1 > y2) { t = y1; y1 = y2; y2 = t; }
	if (x1 < 0) x1 = 0;
	if (y1 < 0) y1 = 0;
	if (x2 >= SCR_WIDTH) x2 = SCR_WIDTH - 1;
	if (y2 >= SCR_HEIGHT) y2 = SCR_HEIGHT - 1;
	if (x1 > x2 || y1 > y2) return;
	count = x2 - x1 + 1;
	for (y = y1; y <= y2; y++)
	{
		pg = (unsigned char)(y >> 5);
		if (pg != cur_pg) { SVGA_SET_PAGE(pg); cur_pg = pg; }
		p = video_buffer + (unsigned int)(((y & 31) << 10) + x1);
		t = count;
		if (x1 & 1) { *p++ = color; t--; }
		pairs = t >> 1;
		p32 = (unsigned long far *)p;
		while (pairs--) *p32++ = col32;
		if (t & 1) *((unsigned int far *)p32) = color;
	}
}


/***24位显示模式下画矩形(不填色)***/
void bar2(int x1,int y1,int x2,int y2,unsigned int color)
{
	Line1(x1,y1,x2,y1,color);
    Line1(x2,y1,x2,y2,color);
	Line1(x1,y1,x1,y2,color);
	Line1(x1,y2,x2,y2,color);
}

void Circle(int xc, int yc, int radius, unsigned int color)
{
	/*画圆圈的定位变量和决策变量*/
	int x, y, d;
	
	/*半径必须为正，否则退出*/
	if (radius <= 0)
	{
		return;
	}
	
	/************************************
	以下运用Bresenham算法生成圆圈。
	该算法是得到公认的成熟的快速算法。
	具体细节略去。
	************************************/
	y = radius;
	d = 3 - radius << 1;
	
	for (x = 0; x <= y; x++)
	{
		Putpixel64k(xc + x, yc + y, color);
		Putpixel64k(xc + x, yc - y, color);
		Putpixel64k(xc - x, yc - y, color);
		Putpixel64k(xc - x, yc + y, color);
		Putpixel64k(xc + y, yc + x, color);
		Putpixel64k(xc + y, yc - x, color);
		Putpixel64k(xc - y, yc - x, color);
		Putpixel64k(xc - y, yc + x, color);
		
		if (d < 0)
		{
			d += x * 4 + 6;
		}
		
		else
		{
			d += (x - y) * 4 + 10;
			y--;
		}
	}
}

void Circlefill(int xc, int yc, int radius, unsigned int color)
{
	/*画圆圈的定位变量和决策变量*/
	int x = 0,
		y = radius,
		dx = 3,
		dy = 2 - radius - radius,
		d = 1 - radius;
	
	/*半径必须为正，否则退出*/
	if (radius <= 0)
	{
		return;
	}
	
	/************************************
	以下运用Bresenham算法生成实心圆。
	该算法是得到公认的成熟的快速算法。
	具体细节略去。
	************************************/
	while (x <= y)
	{
		Line1(xc - x, yc - y, xc + x, yc-y, color);
        Line1(xc - y, yc - x, xc + y, yc-x, color);
        Line1(xc - y, yc + x, xc + y, yc+x, color);
        Line1(xc - x, yc + y, xc + x, yc+y, color);
        
        if (d < 0)
        {
            d += dx;
            dx += 2;
        }
        
        else
        {
            d += (dx + dy);
            dx += 2;
            dy += 2;
            y--;
		}

        x++;
	}
}

void CloseSVGA(void)        
{
    union REGS regs;
    svga_cur_page = 255;
    regs.h.ah=0;
    regs.h.al=0x03;
    int86(0x10,&regs,&regs);     
}

/* 程序化蓝图微点阵背景：替代 2.36MB bg.bmp 读盘与逐像素转换 (~1-2ms) */
void SVGA_draw_dotgrid_bg(void)
{
    static const unsigned int band_cols[4] = {0xF7DF, 0xF7DF, 0xF7DF, 0xF7DF};
    int b, y, x;
    unsigned int far * const video_buffer = (unsigned int far *)0xa0000000L;
    unsigned int dot_col = 0xCEDD;
    unsigned int off;
    unsigned char pg;

    /* 4 段平滑浅冷纸底色（32位高速填充） */
    for (b = 0; b < 4; b++)
        bar1(0, b * 192, SCR_WIDTH - 1, (b + 1) * 192 - 1, band_cols[b]);

    /* 蓝图微点阵（24px 间隔，行级换页直写） */
    for (y = 12; y < SCR_HEIGHT; y += 24)
    {
        pg = (unsigned char)(y >> 5);
        SVGA_SET_PAGE(pg);
        off = (unsigned int)((y & 31) << 10);
        for (x = 12; x < SCR_WIDTH; x += 24)
            video_buffer[off + x] = dot_col;
    }
}

int SaveBMP(int x1, int y1, int x2, int y2)     //储存图像
{
	static int n=1;
	int i = 0, j = 0;
	int height = y2 - y1, width = x2 - x1;
	int color = 0;
	char f[100];
	FILE *fp = NULL;
	if(n<=10)
	{
		sprintf(f,"Save\\save%d.dat",n);
		n++;
	}
	fp = fopen(f, "wb");
	if (fp == NULL)
	{
		exit(1);
	}
	for (i = 0; i<height; i++)
	{
		for (j = 0; j<width; j++)
		{
			color = Getpixel64k(x1 + j, y1 + i);
			fwrite(&color, sizeof(int), 1, fp);
		}
	}
	fclose(fp);
	if(n==11)
	{
		n=1;
		return 10;
	}
	return n-1;
}

void LoadBMP(int x1, int y1, int x2, int y2, int n)     //加载图像
{
	int i = 0, j = 0;
	int height = y2 - y1, width = x2 - x1;
	int color = 0;
	char f[40];
	FILE *fp = NULL;

	sprintf(f,"Save\\save%d.dat",n);

	if((fp=fopen(f,"rb"))==NULL)
	{
		fclose(fp);
		puthz_coverd2(400,400,"当前位置并没有储存路径！",12,32,34,0x000000,0xBDBD);
	}
	else
	{
		fclose(fp);
		fp=NULL;
		if ((fp = fopen(f, "rb"))== NULL)
		{
			exit(1);
		}
		for (i = 0; i<height; i++)
		{
			for (j = 0; j<width; j++)
			{
				fread(&color, sizeof(int), 1, fp);
				Putpixel64k(x1 + j, y1 + i, color);
			}
		}
		fclose(fp);
	}
}


/*******************
功能说明：读取矩形区域图像信息到缓存区
参数说明：读入矩形区域左上和右下顶点坐标，缓存区指针
*******************/
void Get_image(int x0,int y0,int x1,int y1,unsigned int far *save)
{
	int i, j, py, sx, ex, wide = x1 - x0, high = y1 - y0;
	unsigned int far * const VideoBuffer = (unsigned int far *)0xa0000000L;
	unsigned int far *dst;
	unsigned int row_off;
	if (wide <= 0 || high <= 0) return;
	sx = (x0 < 0) ? -x0 : 0;
	ex = (x0 + wide > SCR_WIDTH) ? (SCR_WIDTH - x0) : wide;
	for (i = 0; i < high; i++)
	{
		py = y0 + i;
		if (py < 0 || py >= SCR_HEIGHT) continue;
		SVGA_SET_PAGE((unsigned char)(py >> 5));
		row_off = (unsigned int)((py & 31) << 10) + (unsigned int)x0;
		dst = save + (unsigned long)i * (unsigned long)wide;
		for (j = sx; j < ex; j++)
			dst[j] = VideoBuffer[row_off + j];
	}
}

/*******************
功能说明：从缓存区读出图像信息到矩形区域
参数说明：读入矩形区域左上和右下顶点坐标，缓存区指针
*******************/
void Put_image(int x0,int y0,int x1,int y1,unsigned int far *save)
{
	int i, j, py, sx, ex, wide = x1 - x0, high = y1 - y0;
	unsigned int far * const VideoBuffer = (unsigned int far *)0xa0000000L;
	unsigned int far *src;
	unsigned int row_off;
	if (wide <= 0 || high <= 0) return;
	sx = (x0 < 0) ? -x0 : 0;
	ex = (x0 + wide > SCR_WIDTH) ? (SCR_WIDTH - x0) : wide;
	for (i = 0; i < high; i++)
	{
		py = y0 + i;
		if (py < 0 || py >= SCR_HEIGHT) continue;
		SVGA_SET_PAGE((unsigned char)(py >> 5));
		row_off = (unsigned int)((py & 31) << 10) + (unsigned int)x0;
		src = save + (unsigned long)i * (unsigned long)wide;
		for (j = sx; j < ex; j++)
			VideoBuffer[row_off + j] = src[j];
	}
}

/***画按钮***/
void Cirbar(int x1, int y1, int x2, int y2, unsigned int color)
{
	int y3=(y1+y2)/2;
	int r=(y2-y1)/2;
	Circlefill(x1,y3,r,color);
	Circlefill(x2,y3,r,color);
	bar1(x1,y1,x2,y2,color); 
}


int GenerateBMP(int x1, int y1, int x2, int y2)
{
    static int p = 1;
	int i = 0, j = 0;
	int height = y2 - y1, width = x2 - x1;
	int color = 0;
	char f[40];
	FILE* fp = NULL;

	char* bmpFilePath;
	uint8_t red;
	uint8_t green;
	uint8_t blue;
	unsigned short pixelData;


	// BMP文件头
	uint8_t bmpFileHeader[14] = {
		0x42, 0x4D,       // 文件类型标识 "BM"
		0, 0, 0, 0,       // 文件大小，待填充
		0, 0,             // 保留字段
		0, 0,             // 保留字段
		54, 0, 0, 0       // 数据偏移量
	};

	// BMP信息头
	uint8_t bmpInfoHeader[40] = {
		40, 0, 0, 0,      // 信息头大小
		0, 0, 0, 0,       // 宽度，待填充
		0, 0, 0, 0,       // 高度，待填充
		1, 0,             // 颜色平面数
		24, 0,            // 位深度
		0, 0, 0, 0,       // 压缩类型
		0, 0, 0, 0,       // 图像数据大小，待填充
		0, 0, 0, 0,       // 水平分辨率
		0, 0, 0, 0,       // 垂直分辨率
		0, 0, 0, 0,       // 使用的颜色数
		0, 0, 0, 0        // 重要颜色数
	};

	// 计算文件大小和图像数据大小
	int fileSize = 54 + width * height * 3;
	int imageDataSize = width * height * 3;

    if (p <= 10)
    {
        sprintf(f, "picture\\generated%d.bmp", p);
        p++;
    }
	bmpFilePath=f;
	// 打开文件
	fp = fopen(bmpFilePath, "wb");
	if (fp == NULL)
	{
		exit(1);
	}

	// 填充文件头和信息头的数据大小字段
	bmpFileHeader[2] = (uint8_t)(fileSize);
	bmpFileHeader[3] = (uint8_t)(fileSize >> 8);
	bmpFileHeader[4] = (uint8_t)(fileSize >> 16);
	bmpFileHeader[5] = (uint8_t)(fileSize >> 24);

	bmpInfoHeader[4] = (uint8_t)(width);
	bmpInfoHeader[5] = (uint8_t)(width >> 8);
	bmpInfoHeader[6] = (uint8_t)(width >> 16);
	bmpInfoHeader[7] = (uint8_t)(width >> 24);
	bmpInfoHeader[8] = (uint8_t)(height);
	bmpInfoHeader[9] = (uint8_t)(height >> 8);
	bmpInfoHeader[10] = (uint8_t)(height >> 16);
	bmpInfoHeader[11] = (uint8_t)(height >> 24);
	bmpInfoHeader[20] = (uint8_t)(imageDataSize);
	bmpInfoHeader[21] = (uint8_t)(imageDataSize >> 8);
	bmpInfoHeader[22] = (uint8_t)(imageDataSize >> 16);
	bmpInfoHeader[23] = (uint8_t)(imageDataSize >> 24);

	// 写入文件头和信息头
	fwrite(bmpFileHeader, sizeof(uint8_t), sizeof(bmpFileHeader), fp);
	fwrite(bmpInfoHeader, sizeof(uint8_t), sizeof(bmpInfoHeader), fp);

	// 写入像素数据
	for (i = height - 1; i > -1; i--)
	{
		for (j = 0; j < width; j++)
		{
			// 获取屏幕上指定位置的像素颜色
			color = Getpixel64k(x1 + j, y1 + i);


			// 将颜色分量写入文件
            fputc((((color) & (2*2*2*2*2-1)))<<3, fp); // 红色分量
        	fputc((((color >> 5) & (2*2*2*2*2*2-1)))<<2, fp);  // 绿色分量
        	fputc((((color >>11) & (2*2*2*2*2-1)))<<3, fp);         // 蓝色分量
		}
	}

	// 关闭文件
	fclose(fp);

	// 返回生成的BMP文件路径
    if (p == 11)
    {
        p = 1;
        return 10;
    }
    return p-1;
}
