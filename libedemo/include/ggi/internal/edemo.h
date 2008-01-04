/* $Id: edemo.h,v 1.4 2008/01/04 16:02:11 cegger Exp $
******************************************************************************

   Edemo extension internals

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

#ifndef _GGI_EDEMO_INT_H
#define _GGI_EDEMO_INT_H

#include <ggi/internal/ggi.h>
#include <ggi/edemo.h>

struct edemo_context;

/* Data types for the API functions */
typedef int (edemofunc_function1)(struct edemo_context *ctxt, int arg1);
typedef int (edemofunc_function2)(struct edemo_context *ctxt,
				int arg1, int arg2);

struct edemo_ops {
	edemofunc_function1 *function1; /* Pointer to an API function */
	edemofunc_function2 *function2; /* Pointer to another API function */
};

#define EDEMO_CONTEXTFLAG_PUBLIC   0x0000ffff
#define EDEMO_CONTEXTFLAG_PRIVATE  0xffff0000

#define EDEMO_CONTEXTFLAG_OPENING  0x00010000
#define EDEMO_CONTEXTFLAG_CLOSING  0x00020000

/*
 * A window is visual augmented with the edemo API.
 */
struct edemo_context {
        struct gg_plugin plugin;
        
        uint32_t flags;
        
        /* The visual that we manage */
        struct ggi_visual *vis;
        
        /*
         * I choosed to let the modules handle the ops structure
         * itself (usualy as a static struct), since it will probably
         * not be really necessary to set up a stack of functions
         * implemented in different modules (as in libggi).  - eric
         */
        struct edemo_ops *ops;
        
        /* plugin private data */
        void *priv;
};


/*
 *  MODULE
 *
 * A edemo_module_context if a module that defines an initializer for a
 * edemo_context.
 */
typedef int (edemofunc_context_init)(struct edemo_context *,
                                  const char *,
                                  const char *,
                                  void *);
typedef int (edemofunc_context_exit)(struct edemo_context *);


#define EDEMO_MODULE_CONTEXT      0
struct edemo_module_context {
        
        struct gg_module module;
        edemofunc_context_init *init; /* alloc priv and set up ctxt->ops */
        edemofunc_context_exit *exit; /* free priv */
};

/* Used to access the edemopriv structure for a particular visual. */
#define EDEMO_PRIV(stem) STEM_API_PRIV(stem, libggiedemo)
#define EDEMO_CONTEXT(stem) STEM_API_DATA(stem, libggiedemo, struct edemo_context *)

/*
******************************************************************************
 Mirror API as macros for use within targets
 The difference is, they expect a wmh_context rather than a stem as argument
******************************************************************************
*/

#define _ggiEdemoFunction1(ctxt, x)	(ctxt)->ops->function1((ctxt), (x))
#define _ggiEdemoFunction2(ctxt, x, y)	(ctxt)->ops->function2((ctxt), (x), (y))

#endif /* _GGI_EDEMO_INT_H */
