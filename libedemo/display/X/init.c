/*
******************************************************************************

   Edemo implementation for X target - initialization.

   Authors:	1999 Marcus Sundberg	[marcus@ggi-project.org]
  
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

#include "xedemo.h"


int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	printf("LibEDEMO: GGIdlinit(%p, %s, %p) called for X-edemo sublib\n",
	       vis, args ? args : "(NULL)", argptr);

	XEDEMO_PRIV(vis) = malloc(sizeof(struct xedemo_priv));
	if (XEDEMO_PRIV(vis) == NULL) return GGI_DL_ERROR;

	LIBGGI_EDEMOEXT(vis)->function1 = EDEMO_X_function1;
	LIBGGI_EDEMOEXT(vis)->function2 = EDEMO_X_function2;

	return GGI_DL_EXTENSION;
}


int GGIdlcleanup(ggi_visual *vis)
{
	printf("LibEDEMO: GGIdlcleanup(%p) called for X-edemo sublib\n", vis);

	free(XEDEMO_PRIV(vis));

	XEDEMO_PRIV(vis) = NULL;

	return 0;
}

/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
