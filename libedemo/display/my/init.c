/* $Id: init.c,v 1.6 2006/02/04 22:31:52 soyt Exp $
******************************************************************************

   Edemo implementation for "my" target - everything in a single file.

   Authors:	1999-2000 Marcus Sundberg	[marcus@ggi-project.org]
  
   This code is placed in the public domain and may be used freely for any
   purpose.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include "config.h"
#include <stdio.h>
#include <ggi/internal/edemo.h>
#include <ggi/internal/edemo_debug.h>


static int EDEMO_my_function1(struct edemo_context *ctxt, int arg1)
{
	printf("LibEDEMO: EDEMO_my_function1(%p, %d) called\n",
		(void *)ctxt, arg1);

	return 0;
}	/* EDEMO_my_function1 */


static int EDEMO_my_function2(struct edemo_context *ctxt, int arg1, int arg2)
{
	printf("LibEDEMO: EDEMO_my_function2(%p, %d, %d) called\n",
	       (void *)ctxt, arg1, arg2);

	return 0;
}	/* EDEMO_my_function2 */

static struct edemo_ops edemo_my_ops = {
	EDEMO_my_function1,
	EDEMO_my_function2,
};

static int
EDEMO_my_exit(struct edemo_context *ctxt)
{
	printf("LibEDEMO: EDEMO_my_exit(%p) called for my_edemo sublib\n",
	       (void *)ctxt);

	return 0;
}

static int
EDEMO_my_init(struct edemo_context *ctxt)
{
	printf("LibEDEMO: EDEMO_my_init(%p) called for my_edemo sublib\n",
	       (void *)ctxt);

	ctxt->ops = &edemo_my_ops;
	ctxt->priv = NULL;
	ctxt->flags = 0x0;

	return GGI_OK;
}


struct edemo_module_context EDEMO_my = {
	GG_MODULE_INIT("display-my-edemo", 0, 1, EDEMO_MODULE_CONTEXT),
	EDEMO_my_init,
	EDEMO_my_exit
};

static struct edemo_module_context *_EDEMOdl_my[] = {
	&EDEMO_my,
	NULL
};


EXPORTFUNC int EDEMOdl_my(int item, void **itemptr);

int EDEMOdl_my(int item, void **itemptr)
{
	struct edemo_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct edemo_module_context ***)itemptr;
		*modulesptr = _EDEMOdl_my;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}

	return GGI_ENOTFOUND;
}	/* EDEMOdl_my_edemo */
