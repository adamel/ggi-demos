/*
******************************************************************************

   Edemo implementation for "my" target - everything in a single file.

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

#include <stdio.h>
#include "edemo_int.h"


static int EDEMO_my_function1(ggi_visual_t vis, int arg1)
{
	printf("LibEDEMO: EDEMO_my_function1(%p, %d) called\n", vis, arg1);

	return 0;
}


int EDEMO_my_function2(ggi_visual_t vis, int arg1, int arg2)
{
	printf("LibEDEMO: EDEMO_my_function2(%p, %d, %d) called\n",
	       vis, arg1, arg2);

	return 0;
}


int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	printf("LibEDEMO: GGIdlinit(%p, %s, %p) called for my-edemo sublib\n",
	       vis, args ? args : "(NULL)", argptr);

	LIBGGI_EDEMOEXT(vis)->function1 = EDEMO_my_function1;
	LIBGGI_EDEMOEXT(vis)->function2 = EDEMO_my_function2;

	return GGI_DL_EXTENSION;
}


int GGIdlcleanup(ggi_visual *vis)
{
	printf("LibEDEMO: GGIdlcleanup(%p) called for my-edemo sublib\n", vis);

	return 0;
}

/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
