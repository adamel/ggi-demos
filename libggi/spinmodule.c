/* $Id: spinmodule.c,v 1.7 2004/11/17 20:18:45 cegger Exp $
 * spinmodule.c - written in 1998 by Andreas Beck   becka@ggi-project.org
 *
 * This is a demonstration of LibGGI's functions and can be used as a
 * reference programming example.
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

#include <stdlib.h>
#include <ggi/ggi.h>
#include <ggi/gg.h>

struct module_task {
	int x, y, dx, dy, cnt;
	ggi_pixel c;
	ggi_visual_t vis;

	int xmax, ymax;
};


int module_main(struct gg_task *task);

int module_main(struct gg_task *task)
{
	struct module_task *mt;

	if (task->ncalls < 0)
		return 0;

	if (task->ncalls == 0) {
		/* This task is designed to be started with
		 * ncalls = 0, so on the first call, convert
		 * the hook from a visual to a private struct
		 * with more context data.
		 */
		ggi_mode mode;
		ggi_color c = { 0xffff, 0, 0 };
		mt = malloc(sizeof(struct module_task));
		if (mt == NULL) {
			/* bail */
			task->ncalls = 1;
			return 0;
		}
		mt->vis = (ggi_visual_t)task->hook;
		mt->x = mt->y = 0;
		mt->dx = mt->dy = 1;
		mt->c = ggiMapColor(mt->vis, &c);
		mt->cnt = 6000;
		task->hook = mt;
		task->ncalls = 2;

		ggiSetFlags(mt->vis, GGIFLAG_ASYNC);

		ggiGetMode(mt->vis, &mode);
		mt->xmax = mode.virt.x;
		mt->ymax = mode.virt.y;

		ggiSetGCForeground(mt->vis, 0);
		ggiFillscreen(mt->vis);

		/* Set a colorful palette for the tests.
		   Please note that GGI always uses 16 bit color components,
		   so stretch the values accordingly when porting from DOS 
		   or other libs that make assumptions about palette size.
	
		   On some fixed-palette modes the ggiSetColorfulPalette()
		   call will fail.  We silently ignore that.
		 */

		if (GT_SCHEME(mode.graphtype) == GT_PALETTE) {
			ggiSetColorfulPalette(mt->vis);
		}

		/* Fall through and do one iteration on init */
	}

	mt = (struct module_task *)task->hook;
	
	ggiSetGCForeground(mt->vis, (ggi_pixel) (mt->c++));
	ggiDrawBox(mt->vis, mt->x, mt->y, 10, 10);
	ggiFlushRegion(mt->vis, mt->x - 1, mt->y - 1, 12, 12);	/* tricky - eh ? */
	ggUSleep(10000);
	ggiSetGCForeground(mt->vis, 0);
	ggiDrawBox(mt->vis, mt->x, mt->y, 10, 10);
	mt->x += mt->dx;
	mt->y += mt->dy;
	if (mt->x + 10 > mt->xmax)
		mt->dx = -1;
	if (mt->y + 10 > mt->ymax)
		mt->dy = -1;
	if (mt->x < 1)
		mt->dx = 1;
	if (mt->y < 1)
		mt->dy = 1;

	if (mt->cnt--)
		task->ncalls = 2;
	else 
		task->ncalls = 1;	/* The equivalent to pthread_testcancel() */

	return 0;
}
