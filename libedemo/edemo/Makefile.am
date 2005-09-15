builtins_libs =

include $(srcdir)/builtins.am

INCLUDES = -DBUILDING_LIBEDEMO  -I$(top_srcdir)/include $(extra_includes)
libedemo_la_LIBADD = $(builtins_libs) -lggi -lgg

lib_LTLIBRARIES = libedemo.la

libedemo_la_SOURCES = builtins.c init.c stubs.c
libedemo_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
