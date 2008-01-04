/* $Id: edemotest.c,v 1.2 2004/09/18 12:42:46 cegger Exp $
******************************************************************************

   Demo of the EDEMO extension.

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
#include <stdlib.h>

#include <ggi/gg.h>
#include <ggi/gii.h>
#include <ggi/ggi.h>
#include <ggi/edemo.h>


static int do_demo(struct gg_stem *stem)
{
	/* Try the API functions */
	ggiEdemoFunction1(stem, 42);
	ggiEdemoFunction2(stem, 17, 4711);

	return 0;
}	/* do_demo */



int main(int argc, const char *argv[])
{
	int rc;
	struct gg_stem *stem;
	ggi_mode mode;

	/* Initialize LibGG */
	if (ggInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(EXIT_FAILURE);
	}
	
	stem = ggNewStem(libgii, libggi, libggiedemo, NULL);
	if (stem == NULL) {
		fprintf(stderr, "%s: unable to create new stem, stem\n",
			argv[0]);
		exit(EXIT_FAILURE);
	}

	/* Open the default visual */
	rc = ggiOpen(stem, NULL);
	if (rc < 0) {
		ggPanic("Unable to open default visual\n");
	}
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(stem, GGIFLAG_ASYNC);
	
	/* Set the default mode */
	if (ggiCheckSimpleMode(stem, GGI_AUTO, GGI_AUTO,
				GGI_AUTO, GT_AUTO, &mode) < 0)
	{
		ggPanic("Unable to check default mode\n");
	}
	
	/* Set the default mode */
	if (ggiSetMode(stem, &mode) < 0) {
		ggPanic("Unable to set default mode\n");
	}

	/* Do demo */
	rc = do_demo(stem);

	/* Close visual */
	ggiClose(stem);

	/* Deinitialize EDEMO extension */
	ggDelStem(stem);

	/* Deinitialize LibGG */
	ggExit();

	return 0;
}	/* main */
