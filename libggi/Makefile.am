AUTOMAKE_OPTIONS = 1.4 foreign

bin_PROGRAMS = 3d alpha_ggis dots ggibench giidemo mandel \
		polar rds shmdemo spinmodule.so subdemo te_demo \
		testpattern

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}

LDADD = -lggi

lib_LTLIBRARIES = libspinmodule.la

libspinmodule_la_LIBADD = -lggi -lgg

libspinmodule_la_SOURCES = spinmodule.c

libspinmodule_la_LDFLAGS = ${extra_libraries} -module		\
		-avoid-version -no-undefined -export-symbols	\
		${srcdir}/EXPSYMS_spinmodule

spinmodule.so$(EXEEXT):
	cp ./.libs/libspinmodule.so .

testpattern_LDADD = -lggi -lgg

giidemo_LDADD = -lggi -lgii
subdemo_LDADD = -lggi -lpthread -lgg


EXTRA_DIST = 3d.6 ggibench.h
