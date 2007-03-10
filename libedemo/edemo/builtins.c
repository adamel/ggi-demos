/* $Id: builtins.c,v 1.2 2005/09/15 16:34:58 cegger Exp $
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
#include <stdio.h>
#include <string.h>


typedef int (ggiedemofunc_dlinit)(int, void **);

#ifdef BUILTIN_DISPLAY_MY
ggiedemofunc_dlinit EDEMOdl_my_edemo;
#endif
#ifdef BUILTIN_DISPLAY_X
ggiedemofunc_dlinit EDEMOdl_X_edemo;
#endif


struct target {
	const char *target;
	ggiedemofunc_dlinit *func;
};

static struct target _targets[] = {

#ifdef BUILTIN_DISPLAY_MY
	{ "EDEMOdl_my_edemo", &EDEMOdl_my_edemo },
#endif
#ifdef BUILTIN_DISPLAY_X
	{ "EDEMOdl_X_edemo", &EDEMOdl_X_edemo },
#endif
	{ NULL, NULL }
};


static void *_builtins_get(void * _, const char *symbol)
{
	struct target *t;

	for (t = _targets; t->target != NULL; t++) {
		if (!strcmp(t->target, symbol)) {
			printf("builtin symbol found: '%s'\n", symbol);
			return t->func;
		}
	}
	printf("builtin symbol '%s' not found\n", symbol);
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
