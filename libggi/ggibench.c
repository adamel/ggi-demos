#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <ggi/ggi.h>
#include <ggi/gg.h>

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#ifdef HAVE_GETOPT_H
#include <getopt.h>
#endif

#include "ggibench.h"

/* 
** These are used to create a mask of what benchmarks to run 
*/
enum {
	DRAWPIXEL=1,
	DRAWLINE=2,
	DRAWHLINE=4,
	DRAWVLINE=8,
	DRAWBOX=16,
	COPYBOX=32,
	PUTC=64,
	PUTS=128
};

static ggi_mode mode;
static int length = 5;
static uint32_t flags = 0xffffffff;

static inline void setup_drawpixel(ggi_visual_t vis);
static inline void bench_drawpixel(ggi_visual_t vis);
static inline void setup_drawline(ggi_visual_t vis);
static inline void bench_drawline(ggi_visual_t vis);
static inline void setup_drawhline(ggi_visual_t vis);
static inline void bench_drawhline(ggi_visual_t vis);
static inline void setup_drawvline(ggi_visual_t vis);
static inline void bench_drawvline(ggi_visual_t vis);
static inline void setup_drawbox(ggi_visual_t vis);
static inline void bench_drawbox(ggi_visual_t vis);
static inline void setup_copybox(ggi_visual_t vis);
static inline void bench_copybox(ggi_visual_t vis);
static inline void setup_putc(ggi_visual_t vis);
static inline void bench_putc(ggi_visual_t vis);
static inline void setup_puts(ggi_visual_t vis);
static inline void bench_puts(ggi_visual_t vis);
static inline int time_delta(const struct timeval start, 
    const struct timeval end);

/* run a benchmark and return the number of operations per second */
static void show_usage(void);

int main(int argc, char *argv[])
{
	int err;
	ggi_visual_t vis;
	int opt = -1;
	
	while ((opt = getopt(argc, argv, "t:f:")) != -1 ) {
	
		if (opt == 't')
			length = strtoul(optarg, NULL, 10);
		else if (opt == 'f')
			flags = strtoul(optarg, NULL, 16);
		else
			show_usage();
	}

	err = ggiInit();
	if (err < 0) {
		printf("ggiInit failed (%d)\n", err);
		return err;
	}

	vis = ggiOpen(NULL);
	if (!vis) {
		printf("ggiOpen failed\n");
		return -1;
	}
	
	err = ggiSetSimpleMode(vis, GGI_AUTO, GGI_AUTO, 0, GT_AUTO);
	if (err != 0) {
		printf("ggiSetSimpleMode failed (%d)\n", err);
		return err;
	}

	ggiGetMode(vis, &mode);

#define BENCHMARK(f) \
	double ops_per_sec = 0.0; \
	uint32_t ops = 0; \
	struct timeval start, finish; \
	\
	ggiSetGCForeground(vis, 0); \
	ggiFillscreen(vis); \
	ggiFlush(vis); \
	\
	setup_##f(vis); \
	ggCurTime(&start); \
	do { \
	\
		bench_##f(vis); \
		ops++; \
		ggCurTime(&finish); \
	} while (time_delta(start,finish) < length); \
	\
	ops_per_sec = ((double)ops) / time_delta(start, finish); \
    
	printf("Running benchmarks for %dx%d resolution\n",
		mode.visible.x, mode.visible.y);
	printf("--------------------------------------------------\n");
	if (flags & DRAWPIXEL) {
    		BENCHMARK(drawpixel);
		printf("ggiDrawPixel:\t%d pixels/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & DRAWLINE) {
		BENCHMARK(drawline);
		printf("ggiDrawLine:\t%d lines/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & DRAWHLINE) {
		BENCHMARK(drawhline);
		printf("ggiDrawHLine:\t%d lines/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & DRAWVLINE) {
		BENCHMARK(drawvline);
		printf("ggiDrawVLine:\t%d lines/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & DRAWBOX) {
		BENCHMARK(drawbox);
		printf("ggiDrawBox:\t%d boxes/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & COPYBOX) {
		BENCHMARK(copybox);
		printf("ggiCopyBox:\t%d copies/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & PUTC) {
		BENCHMARK(putc);
		printf("ggiPutc:\t%d strings/second\n", (uint32_t)ops_per_sec);
	}
	if (flags & PUTS) {
		BENCHMARK(puts);
		printf("ggiPuts:\t%d strings/second\n", (uint32_t)ops_per_sec);
	}
#undef BENCHMARK
	ggiClose(vis);
	return ggiExit();
}

void show_usage()
{
	puts("ggibench Copyright (c) 2003 Paul Redmond.");
	puts("This software is distributed under the GNU General Public License.");
	puts("");
	puts("Usage: ggibench [flags]");
	puts("");
	puts("ggibench is a simple utility for benchmarking the performance of various libGGI");
	puts("drawing operation.");
	puts("");
	puts("The optional flags argument can be used to specify which benchmarks to run."); 
	puts("flags is a hexadecimal value created by performing a bit-wise OR on the");
	puts("following decimal values:");
	puts("");
	puts("\t1   - ggiPutPixel");
	puts("\t2   - ggiDrawLine");
	puts("\t4   - ggiDrawHLine");
	puts("\t8   - ggiDrawVLine");
	puts("\t16  - ggiDrawBox");
	puts("\t32  - ggiCopyBox");
	puts("\t64  - ggiPutc");
	puts("\t128 - ggiPuts");
	puts("");
	puts("example: 30 (or 0x30)  specifies ggiDrawBox and ggiCopyBox");
	puts("");
	exit(0);
}

static inline int time_delta(const struct timeval start, 
    const struct timeval end)
{
	return (((end.tv_sec*1000000+end.tv_usec) -
	  (start.tv_sec*1000000+start.tv_usec))/1000000.0);
}

/* 
** draw pixels at random coordinates using ggiDrawPixel 
*/
void setup_drawpixel(ggi_visual_t vis) {}
void bench_drawpixel(ggi_visual_t vis)
{
	ggiSetGCForeground(vis, (unsigned int)(rand()) % 0xffffff);
	ggiDrawPixel(vis, 
		rand()%mode.visible.x, 
		rand()%mode.visible.y);
}

void setup_drawline(ggi_visual_t vis) {}
void bench_drawline(ggi_visual_t vis)
{
	ggiSetGCForeground(vis, (unsigned int)(rand()) % 0xffffff);
	ggiDrawLine(vis,
		rand()%mode.visible.x, 
		rand()%mode.visible.y,
		rand()%mode.visible.x, 
		rand()%mode.visible.y);
}

void setup_drawhline(ggi_visual_t vis) {}
void bench_drawhline(ggi_visual_t vis)
{
	int x = rand()%mode.visible.x;

	ggiSetGCForeground(vis, (unsigned int)(rand()) % 0xffffff);
	ggiDrawHLine(vis,
		x, 
		rand()%mode.visible.y,
		rand()%(mode.visible.x-x));
}

void setup_drawvline(ggi_visual_t vis) {}
void bench_drawvline(ggi_visual_t vis)
{
	int y = rand()%mode.visible.y;

	ggiSetGCForeground(vis, (unsigned int)(rand()) % 0xffffff);
	ggiDrawVLine(vis,
		rand()%mode.visible.x, 
		y,
		rand()%(mode.visible.y-y));
}

void setup_drawbox(ggi_visual_t vis) {}
void bench_drawbox(ggi_visual_t vis)
{
	int x = rand()%mode.visible.x,
	    y = rand()%mode.visible.y;

	ggiSetGCForeground(vis, (unsigned int)(rand()) % 0xffffff);
	ggiDrawBox(vis,
		x,
		y,
		rand()%(mode.visible.x - x),
		rand()%(mode.visible.y - y));
}

/*
** copy a portion of the visual to a random coordinate on the screen using 
** ggiCopyBox
*/
void setup_copybox(ggi_visual_t vis) 
{
	unsigned int x = 0, y = 0;
	unsigned const char *colors = (unsigned const char*)ggi_logo.pixel_data;
	ggi_color color;
	
	color.a = 0xFFFF;
	
	for (y = 0; y < ggi_logo.height; y++) {
		for (x = 0; x < ggi_logo.width; x++) {
			color.r = (*colors++) << 8;
			color.g = (*colors++) << 8;
			color.b = (*colors++) << 8;
			ggiPutPixel(vis, (int)x, (int)y, ggiMapColor(vis, &color));
		}
	}

	ggiFlushRegion(vis, 0,0, (int)x, (int)y);
}

void bench_copybox(ggi_visual_t vis)
{
	int x = rand() % mode.visible.x;
	int y = rand() % mode.visible.y;

	if ((x < (int)ggi_logo.width) && (y < (int)ggi_logo.height))
		x = ggi_logo.width;

	ggiCopyBox(vis,
		0,
		0,
		(int)ggi_logo.width,
		(int)ggi_logo.height,
		x, y);
}

/*
** draw a single character at a random coordinate on the screen using ggiPutc
*/
void setup_putc(ggi_visual_t vis) {}
void bench_putc(ggi_visual_t vis)
{
	ggiSetGCForeground(vis, (ggi_pixel)(rand()) % 0xffffff);
	ggiPutc(vis,
		rand() % (mode.visible.x),
		rand() % (mode.visible.y),
		(char)(rand() % 127));
}

/*
** draw strings at a random coordinates on the screen using ggiPuts.  Strings 
** come from the GGI/KGI IRC hall of fame ;)
*/
void setup_puts(ggi_visual_t vis) {}
void bench_puts(ggi_visual_t vis)
{
#define NUM_STRINGS 7
	static const char *names[NUM_STRINGS] = {
		"golbez",
		"philbo",
		"cow",
		"bughunter",
		"skids",
		"soyt",
		"Foske"
	};
	int i = rand()%NUM_STRINGS;
	ggiSetGCForeground(vis, (ggi_pixel)(rand()) % 0xffffff);
	ggiPuts(vis,
		rand() % (mode.visible.x),
		rand() % (mode.visible.y),
		names[i]);
}
