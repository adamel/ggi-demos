INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)

libX_edemo_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
noinst_LTLIBRARIES = libX_edemo.la

libX_edemo_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS xedemo.h
