AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = titler vr m4

bin_PROGRAMS = 3d alpha_ggis dots ggibench giidemo mandel \
		polar rds shmdemo spin.so subdemo te_demo \
		testpattern

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}

LDADD = -lggi

lib_LTLIBRARIES = libspinmodule.la

libspinmodule_la_LIBADD = -lggi

libspinmodule_la_SOURCES = spinmodule.c

libspinmodule_la_LDFLAGS = ${extra_libraries} -module		\
		-avoid-version -no-undefined -export-symbols	\
		${srcdir}/EXPSYMS_spinmodule

spin.so$(EXEEXT):
	cp ./.libs/libspinmodule.${DLLEXT} ${top_builddir}

DISTCLEANFILES = config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh \
	3d.6 ggibench.h
