builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBEDEMO
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggiedemo"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libedemo_la_LIBADD = $(builtins_libs) -lggi -lgg
lib_LTLIBRARIES = libedemo.la

libedemo_la_SOURCES = builtins.c init.c stubs.c
BUILT_SOURCES = $(top_builddir)/edemo/builtins.inc
libedemo_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/edemo/builtins.inc: $(top_srcdir)/libedemo.conf.in
	SED=$(SED) $(srcdir)/genconf.sh $(top_srcdir) libedemo.conf.in >$@

