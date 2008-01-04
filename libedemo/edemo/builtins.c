/* $Id: builtins.c,v 1.3 2007/03/10 12:32:39 soyt Exp $
******************************************************************************

   Edemo builtin target bindings

   Authors:	2005 Christoph Egger
  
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
#include <ggi/gg.h> /* We use LibGG to manage config files */
#include <ggi/internal/edemo.h>
#include <ggi/internal/edemo_debug.h>
#include <string.h>


#ifdef BUILTIN_DISPLAY_MY
extern struct gg_module EDEMO_my;
#endif
#ifdef BUILTIN_DISPLAY_X
extern struct gg_module EDEMO_x;
#endif


static struct gg_module *modules[] = {

#ifdef BUILTIN_DISPLAY_MY
	&EDEMO_my,
#endif
#ifdef BUILTIN_DISPLAY_X
	&EDEMO_x,
#endif
	NULL
};


static int
EDEMOdl(int item, void ***itemptr)
{
	struct gg_module ***modulesptr;

	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gg_module ***)itemptr;
		*modulesptr = modules;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}

	return GGI_ENOTFOUND;
}

static void *
_builtins_get(void * _, const char *symbol)
{
	if (!strcmp(symbol, "EDEMOdl"))
		return (void *)EDEMOdl;
	DPRINT_LIBS("! builtin symbol '%s' not found\n", symbol);
	return NULL;
}

static struct gg_scope *_builtins;

void _ggiedemoInitBuiltins(void);
void _ggiedemoExitBuiltins(void);

void _ggiedemoInitBuiltins(void)
{
	_builtins = ggNewScope("@libggiedemo", NULL, &_builtins_get, NULL);
}

void _ggiedemoExitBuiltins(void)
{
	ggDelScope(_builtins);
}


#ifndef HAVE_CONFFILE
const char const *_ggiedemobuiltinconf[] = {
#include "builtins.inc"
	NULL
};
#endif /* HAVE_CONFFILE */
