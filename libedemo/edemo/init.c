/* $Id: init.c,v 1.8 2006/02/04 22:31:52 soyt Exp $
******************************************************************************

   Edemo extension initialization.

   Authors:	1999 Andreas Beck		[becka@ggi-project.org]
   		1999-2000 Marcus Sundberg	[marcus@ggi-project.org]
  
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
#include <string.h>

#include "config.h"
#include <ggi/errors.h>
#include <ggi/internal/edemo.h>
#include <ggi/internal/edemo_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/* The libedemo API */

static ggfunc_api_op_init ggiedemo_init;
static ggfunc_api_op_exit ggiedemo_exit;
static ggfunc_api_op_attach ggiedemo_attach;
static ggfunc_api_op_detach ggiedemo_detach;
/* static ggfunc_api_getenv ggiedemo_getenv; */
static ggfunc_api_op_plug ggiedemo_plug;
static ggfunc_api_op_unplug ggiedemo_unplug;

static struct gg_api_ops ggiedemo_ops = {
	ggiedemo_init,
	ggiedemo_exit,
	ggiedemo_attach,
	ggiedemo_detach,
	NULL, /* ggiedemo_getenv, */
	ggiedemo_plug,
	ggiedemo_unplug
};

static struct gg_api ggiedemo = GG_API_INIT("ggiedemo", 1, 0, &ggiedemo_ops);

struct gg_api *libggiedemo = &ggiedemo;

/* Static variables */

#ifdef HAVE_CONFFILE
static char      _edemoconfstub[512] = EDEMOCONFFILE;
static char     *_edemoconffile      = _edemoconfstub+EDEMOTAGLEN;
#else
extern const char const *_ggiedemobuiltinconf[];
#endif

static struct gg_observer *observer;

#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(EDEMOCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
                   strlen(confdir) + 1 + strlen(EDEMOCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *ggiEdemoGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
        /* On Win32 we allow overriding of the compiled in path. */
        const char *envdir = getenv("GGI_CONFDIR");
        if (envdir) return envdir;
#endif
        return _edemoconfdir;
#else /* HAVE_CONFFILE */
        return NULL;
#endif /* HAVE_CONFFILE */
}


/* Dummy function which returns GGI_ENOFUNC; 
   We use this to reset the function pointers */
static int dummyfunc(void)
{
	printf("LibEDEMO: dummyfunc() of LibEDEMO called\n");

	return GGI_ENOFUNC;
}	/* dummyfunc */

static struct edemo_ops edemo_noop = {
	(edemofunc_function1 *)dummyfunc,
	(edemofunc_function2 *)dummyfunc,
};

static int
_edemo_reconfigure(struct edemo_context *ctxt)
{
        int i;
        char api[GGI_MAX_APILEN], args[GGI_MAX_APILEN];
        struct gg_stem *stem;
        struct gg_plugin *self;

        DPRINT_CORE("_edemo_reconfigure ctxt=%p\n", ctxt);
        
        stem = ctxt->plugin.stem;

        if (ctxt->plugin.module) {
                /* we already have an implementation */
                DPRINT("Closing current implementation: %s\n",
                       ctxt->plugin.module->name);
                ggClosePlugin(&ctxt->plugin);
        }
        
        for(i=0; ggiGetAPI(stem, i, api, args)==0; i++) {
                ggstrlcat(api, "-edemo", sizeof(api));
                DPRINT_LIBS("Trying #%d: %s(%s)\n", i, api, args);
                
                self = ggPlugModule(libggiedemo, stem, api, args, NULL);
                if(self) {
                        LIB_ASSERT(self == &ctxt->plugin, "plugin mismatch");
                        return GGI_OK;
                }
        }
        
        DPRINT_CORE("! _edemo_reconfigure ctxt=%p FAILED!\n", ctxt);
        return GGI_ENOFUNC;
}

static int
_edemo_setup_for_ggi_visual(struct edemo_context *ctxt, struct ggi_visual *vis)
{
        DPRINT_CORE("_edemo_setup_for_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
        LIB_ASSERT(ctxt != NULL, "NULL window\n");
        LIB_ASSERT(vis != NULL, "NULL visual\n");
        LIB_ASSERT(ctxt->vis == NULL, "EDEMO context already bound to a visual\n");
        ctxt->vis = vis;
        return GGI_OK;
}

static int
ggiedemo_attach(struct gg_api *api, struct gg_stem *stem)
{
        struct gg_api *_api;
        struct edemo_context *ctxt;
        
        EDEMO_PRIV(stem) = ctxt = calloc(1, sizeof(*ctxt));
        if (!ctxt)
                return GGI_ENOMEM;

        /*
         * We are not really a plugin yet, until we are plugged to an
         * implementation.
         */

        ctxt->plugin.channel = ggNewChannel(ctxt, NULL);
        ctxt->plugin.stem = stem;
        ctxt->ops = &edemo_noop;
        
        /*
         * XXX Should libggiedemo not attach ggi itself, but it
         * should just react on ggi attachment and mode changes.
         */
#if 0
        rc = ggiAttach(stem);
        if (rc < 0) {
                ggDelChannel(ctxt->plugin.channel);
                EDEMO_PRIV(stem) = NULL;  
                free(ctxt);
                return rc;
        }
#endif
        
        _api = ggGetAPIByName("ggi");
        if(_api != NULL && STEM_HAS_API(stem, _api) &&
           GGI_VISUAL(stem) != NULL)
        {
                /*
                 * Libggi is already attached when libggiedemo was attached.
                 * If the visual is already opened, we must (re)open the
                 * edemo implementation.
                 */
                DPRINT("GGI already attached and opened\n");
                /* XXX what if that fails? do we report it? */
                _edemo_setup_for_ggi_visual(ctxt, GGI_VISUAL(stem));
                _edemo_reconfigure(ctxt);
        }
        
        return 0;
}


static void
_edemo_tear_down_ggi_visual(struct edemo_context *ctxt, struct ggi_visual *vis)
{
        
        DPRINT_CORE("_edemo_tear_down_ggi_visual ctxt=%p vis=%p\n", ctxt, vis);
        
        LIB_ASSERT(ctxt != NULL, "NULL window\n");
        LIB_ASSERT(ctxt->vis == vis, "wrong visual\n");

        if (vis == NULL)
                return;
        
        if (ctxt->plugin.module)
                ggClosePlugin(&ctxt->plugin);

        ctxt->vis = NULL;
}


static void
ggiedemo_detach(struct gg_api *api, struct gg_stem *stem)
{
        struct edemo_context *ctxt;
        
        DPRINT_CORE("ggiedemo_detach(%p, %p)\n", api, stem);
        
        ctxt = EDEMO_CONTEXT(stem);
        
        if(ctxt->vis)
                _edemo_tear_down_ggi_visual(ctxt, ctxt->vis);
                        
        free(ctxt);
        
        EDEMO_PRIV(stem) = NULL;
}


static int
_edemo_observe_visual(void *arg, uint32_t msg, void *data)
{
        struct edemo_context *ctxt;
        struct ggi_visual *vis;
        
        ctxt = arg;
        
        switch (msg) {

        case GGI_OBSERVE_VISUAL_OPENED:
                DPRINT("_edemo_observe_visual: visual opened\n");
                vis = data;
                _edemo_setup_for_ggi_visual(ctxt, vis);
                _edemo_reconfigure(ctxt);
                break;
                
        case GGI_OBSERVE_VISUAL_CLOSED:
                DPRINT("_edemo_observe_visual: visual closed %p\n", data);
                vis = data;
                _edemo_tear_down_ggi_visual(ctxt, vis);
                break;

        case GGI_OBSERVE_VISUAL_APILIST:
                DPRINT("_edemo_observe_visual: visual apilist change\n");
                _edemo_reconfigure(ctxt);
                break;
        }
        return 0;
}


static int
_edemo_observe_libggi(void *arg, uint32_t msg, void *data)
{
        struct gg_message_api_stem *apistem;
        struct ggi_visual *vis;

        switch (msg) {
        case GG_MESSAGE_API_ATTACH:
                apistem = data;
                /*
                 * apistem->api is necessarily libggi, since the observer
                 * was registered on libggi->channel
                 */
                DPRINT("_edemo_observe_libggi: \"%s\" attached to stem %p\n",
                       apistem->api->name,
                       apistem->stem);
                if (STEM_HAS_API(apistem->stem, libggiedemo)) {
                        _edemo_setup_for_ggi_visual(EDEMO_CONTEXT(apistem->stem),
                                                  GGI_VISUAL(apistem->stem));
                        _edemo_reconfigure(EDEMO_CONTEXT(apistem->stem));
                }
                break;
                
        case GG_MESSAGE_API_DETACH:
                apistem = data;
                DPRINT("_edemo_observe_libggi: \"%s\" detached from stem %p\n",
                       apistem->api->name,
                       apistem->stem);
                if (STEM_HAS_API(apistem->stem, libggiedemo)) {
                        _edemo_tear_down_ggi_visual(EDEMO_CONTEXT(apistem->stem),
                                                  GGI_VISUAL(apistem->stem));
                }
                break;
                
        case GG_MESSAGE_API_EXIT:
                /* We don't care because we must have been detached already */
                break;

        case GGI_OBSERVE_VISUAL_OPENED:
        case GGI_OBSERVE_VISUAL_CLOSED:
        case GGI_OBSERVE_VISUAL_APILIST:
                /*
                 * XXX Should these messages really be posted to this
                 * channel?  I think not; clarify this in libggi. For
                 * now, we do as if the observer was installed on the
                 * ggi attachement.
                 */
                vis = data;
                if (STEM_HAS_API(vis->instance.stem, libggiedemo))
                        _edemo_observe_visual(EDEMO_CONTEXT(vis->instance.stem),
                                            msg, vis);
                break;
        }

        return GGI_OK;
}


static int
ggiedemo_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
        struct edemo_context *ctxt;       
        struct edemo_module_context *module;

        DPRINT_CORE("ggiedemo_unplug(%p)\n", plugin);

        LIB_ASSERT(plugin->module->klass == EDEMO_MODULE_CONTEXT, "bad module!");
        module = (struct edemo_module_context *)plugin->module;

        ctxt = (struct edemo_context *)plugin;

        if(ctxt->flags & EDEMO_CONTEXTFLAG_CLOSING) {
                DPRINT_CORE("! plugin is already being closed.\n");
                return GGI_EBUSY;
        }

        /* forbid further registration on this module */
        ctxt->flags |= EDEMO_CONTEXTFLAG_CLOSING;
        
        if(module->exit)
                module->exit(ctxt);

        ctxt->ops = &edemo_noop;
        ctxt->plugin.module = NULL;
        
        return GGI_OK;
}


static int
ggiedemo_plug(struct gg_api *api, struct gg_module *_module,
            struct gg_stem *stem, 
            const char *argstr,
            void *argptr,
            struct gg_instance **res)
{
        struct edemo_module_context *module;
        struct edemo_context *ctxt;
        int err;

        LIB_ASSERT(_module->klass == EDEMO_MODULE_CONTEXT, "already plugged!");
        module = (struct edemo_module_context *)_module;
        
        ctxt = EDEMO_CONTEXT(stem);
        
        LIB_ASSERT(ctxt->plugin.module == NULL, "already plugged!");
        
        ctxt->plugin.module = _module;
        if ((err = module->init(ctxt, _module->name, argstr, argptr)) < 0) {
                DPRINT_CORE("! init failed\n");
                ctxt->ops = &edemo_noop;
                ctxt->plugin.module = NULL;
                return err;
        }
        *res = &ctxt->plugin;
        
        return GGI_OK;
}


void _ggiedemoInitBuiltins(void);
void _ggiedemoExitBuiltins(void);


/* Initialize the extension
 */
int ggiEdemoInit(void)
{
	return ggInitAPI(libggiedemo);
}

static int
ggiedemo_init(struct gg_api *api)
{
	int err;
        const char *str;
#ifdef HAVE_CONFFILE
        const char *confdir;
        char *conffile;
#endif

        str = getenv("EDEMO_DEBUGSYNC");
        if (str != NULL) {
                _edemoDebug |= DEBUG_SYNC;
        }
        
        str = getenv("EDEMO_DEBUG");
        if (str != NULL) {
                _edemoDebug |= atoi(str) & DEBUG_ALL;
                DPRINT_CORE("%s Debugging=%d\n",
                            DEBUG_ISSYNC ? "sync" : "async",
                            _edemoDebug);
        }

#ifdef HAVE_CONFFILE
        confdir = ggiEdemoGetConfDir();
        /* two extra bytes needed. One for the slash and one for the
         * terminator (\0)
         */
        conffile = malloc(CONF_SIZE);
        if (!conffile) {
                fprintf(stderr, "Libggiedemo: unable to allocate memory for config
 filename.\n");
                err = GGI_ENOMEM;
                goto err0;
        }
#ifndef PIC
        snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
        snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
                CONF_FORMAT, confdir, EDEMOCONFFILE);

        err = ggLoadConfig(conffile, &api->config);
        free(conffile);
        if (err != GGI_OK) {
                fprintf(stderr,"Libggiedemo: couldn't open %s.\n",
                        conffile);
                goto err0;
        }
#else /* HAVE_CONFFILE */
        do {
                char arrayconf[40];
                snprintf(arrayconf, sizeof(arrayconf),
                        "array@%p", (const void *)_ggiedemobuiltinconf);
                err = ggLoadConfig(arrayconf, &api->config);
                if (err != GGI_OK) {
                        fprintf(stderr, "Libggiedemo: fatal error - "
                                        "could not load builtin config\n");
                        goto err1;
                }
        } while (0);
#endif /* HAVE_CONFFILE */

        ggiInit();
        observer = ggObserve(libggi->channel, _edemo_observe_libggi, NULL);

	_ggiedemoInitBuiltins();

        return GGI_OK;


#ifndef HAVE_CONFFILE
err1:
        ggFreeConfig(api->config);      
        api->config = NULL;
#else
err0:
#endif
        return err;
}


/* Deinitialize the extension
 */
int ggiEdemoExit(void)
{
	return ggExitAPI(libggiedemo);
}

static void
ggiedemo_exit(struct gg_api *api)
{
	_ggiedemoExitBuiltins();
	
        ggDelObserver(observer);
        ggiExit();
        ggFreeConfig(api->config);
        api->config = NULL;

        return;
}

/* Attach the extension to a visual
 */
int ggiEdemoAttach(struct gg_stem *stem)
{
	return ggAttach(libggiedemo, stem);
}

/* Detach the extension from a visual
 */
int ggiEdemoDetach(struct gg_stem *stem)
{
	return ggDetach(libggiedemo, stem);
}
