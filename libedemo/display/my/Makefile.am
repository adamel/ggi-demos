INCLUDES = -I$(top_srcdir)/include $(extra_includes)
my_edemo_la_LIBADD = $(top_builddir)/edemo/libedemo.la
my_edemo_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = my_edemo.la

my_edemo_la_SOURCES = init.c

sublibdir = $(libdir)/ggi/edemo/display

EXTRA_DIST = EXPSYMS myedemo.h
