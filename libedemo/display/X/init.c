/* $Id: init.c,v 1.7 2006/02/04 22:31:52 soyt Exp $
******************************************************************************

   Edemo implementation for X target - initialization.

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
#include "xedemo.h"
#include <string.h>
#include <ggi/internal/edemo_debug.h>

static struct edemo_ops edemo_x_ops = {
	EDEMO_X_function1,
	EDEMO_X_function2,
};

static int
EDEMO_x_exit(struct edemo_context *ctxt)
{
	struct ggiedemo_x_priv *priv = ctxt->priv;

	if (priv != NULL) {
		free(priv);
		ctxt->priv = NULL;
	}

	return GGI_OK;
}

static int
EDEMO_x_init(struct edemo_context *ctxt,
		const char *tgt,
		const char *args,
		void *argptr)
{
	struct ggiedemo_x_priv *ggiedemo_xpriv = NULL;

	ctxt->ops = &edemo_x_ops;

	LIB_ASSERT(ctxt->priv == NULL, "GGIopen() called the second time?\n");

	ggiedemo_xpriv = calloc(1, sizeof(struct ggiedemo_x_priv));
	if (ggiedemo_xpriv == NULL) {
		return GGI_ENOMEM;
	}
	ctxt->priv = ggiedemo_xpriv;

	ctxt->flags = 0x0;

	return GGI_OK;
}


struct edemo_module_context EDEMO_x = {
	GG_MODULE_INIT("display-x-edemo", 0, 1, EDEMO_MODULE_CONTEXT),
	EDEMO_x_init,
	EDEMO_x_exit
};

static struct edemo_module_context *_EDEMOdl_x[] = {
	&EDEMO_x,
	NULL
};


EXPORTFUNC int EDEMOdl_x(int item, void **itemptr);

int EDEMOdl_x(int item, void **itemptr)
{
	struct edemo_module_context ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct edemo_module_context ***)itemptr;
		*modulesptr = _EDEMOdl_x;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
