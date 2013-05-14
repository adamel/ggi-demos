AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiedemo.display.X"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libX_edemo_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
noinst_LTLIBRARIES = libX_edemo.la

libX_edemo_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS xedemo.h

MAINTAINERCLEANFILES = Makefile.in
