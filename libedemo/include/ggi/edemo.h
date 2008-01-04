/* $Id: edemo.h,v 1.2 2004/09/18 12:42:47 cegger Exp $
******************************************************************************

   Edemo extension API header file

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

#ifndef _GGI_EDEMO_H
#define _GGI_EDEMO_H

#include <ggi/ggi.h>
#include <ggi/edemo-defs.h>

__BEGIN_DECLS

GGIEDEMOAPIVAR struct gg_api *libggiedemo;

/* Get the master config dir
 */
GGIEDEMOAPIFUNC const char *ggiEdemoGetConfDir(void);

/* Extension management
 */
GGIEDEMOAPIFUNC int ggiEdemoInit(void);
GGIEDEMOAPIFUNC int ggiEdemoExit(void);

GGIEDEMOAPIFUNC int ggiEdemoAttach(struct gg_stem *stem);
GGIEDEMOAPIFUNC int ggiEdemoDetach(struct gg_stem *stem);

/* API functions
 */

GGIEDEMOAPIFUNC int ggiEdemoFunction1(struct gg_stem *stem, int arg1);
GGIEDEMOAPIFUNC int ggiEdemoFunction2(struct gg_stem *stem, int arg1, int arg2);

__END_DECLS

#endif /* _GGI_EDEMO_H */
