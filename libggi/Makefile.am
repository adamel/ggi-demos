ACLOCAL_AMFLAGS = -I m4

SUBDIRS = titler vr m4

bin_PROGRAMS = 3d alpha_ggis dots ggibench giidemo mandel \
		polar rds shmdemo subdemo te_demo \
		testpattern

AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_builddir}
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = -lggi

lib_LTLIBRARIES = libspinmodule.la

libspinmodule_la_LIBADD = -lggi

libspinmodule_la_SOURCES = spinmodule.c

libspinmodule_la_LDFLAGS = ${extra_libraries} -module		\
		-avoid-version -no-undefined -export-symbols	\
		${srcdir}/EXPSYMS_spinmodule

DISTCLEANFILES = config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh \
	3d.6 ggibench.h
