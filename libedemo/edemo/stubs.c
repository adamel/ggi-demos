/* $Id: stubs.c,v 1.2 2004/09/18 12:42:47 cegger Exp $
******************************************************************************

   Edemo extension stubs.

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

#include "config.h"
#include <ggi/internal/edemo.h>


int ggiEdemoFunction1(struct gg_stem *stem, int arg1)
{
	struct edemo_context *ctxt = EDEMO_CONTEXT(stem);

	printf("LibEDEMO: edemoFunction1(%p, %d) called\n",
	       (void *)stem, arg1);

	return _ggiEdemoFunction1(ctxt, arg1);
}	/* ggiEdemoFunction1 */


int ggiEdemoFunction2(struct gg_stem *stem, int arg1, int arg2)
{
	struct edemo_context *ctxt = EDEMO_CONTEXT(stem);

	printf("LibEDEMO: edemoFunction2(%p, %d, %d) called\n",
	       (void *)stem, arg1, arg2);

	return _ggiEdemoFunction2(ctxt, arg1, arg2);
}	/* ggiEdemoFunction2 */
