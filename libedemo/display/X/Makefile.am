INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_edemo_la_LIBADD = $(top_builddir)/edemo/libedemo.la \
	$(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
X_edemo_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X_edemo.la

X_edemo_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/edemo/display

EXTRA_DIST = EXPSYMS xedemo.h
