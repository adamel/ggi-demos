INCLUDES = -DBUILDING_LIBEDEMO  -I$(top_srcdir)/include $(extra_includes)
libedemo_la_LIBADD = -lggi -lgg

lib_LTLIBRARIES = libedemo.la

libedemo_la_SOURCES = init.c stubs.c
libedemo_la_LDFLAGS = $(extra_libraries) -version-info 1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

ggiincludedir = $(includedir)/ggi
ggiinclude_HEADERS = edemo.h
internincludedir = $(includedir)/ggi/internal
interninclude_HEADERS = edemo_int.h

EXTRA_DIST = EXPSYMS
