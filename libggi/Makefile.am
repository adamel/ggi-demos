AUTOMAKE_OPTIONS = 1.4 foreign

bin_PROGRAMS = 3d alpha_ggis dots ggibench giidemo mandel \
		polar rds shmdemo spinmodule.so subdemo te_demo \
		testpattern

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}


lib_LTLIBRARIES = libspinmodule.la

libspinmodule_la_LIBADD = -lggi

libspinmodule_la_SOURCES = spinmodule.c

libspinmodule_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 \
	-no-undefined -export-symbols $(srcdir)/EXPSYMS_spinmodule

spinmodule.so:
	cp ./.libs/libspinmodule.so .

dnl 3d_LDADD = -lggi
alpha_ggis_LDADD = -lggi
dots_LDADD = -lggi
ggibench_LDADD = -lggi
giidemo_LDADD = -lggi
mandel_LDADD = -lggi
polar_LDADD = -lggi
rds_LDADD = -lggi
shmdemo_LDADD = -lggi
subdemo_LDADD = -lggi
te_demo_LDADD = -lggi
testpattern_LDADD = -lggi

giidemo_LDADD = -lggi -lgii
subdemo_LDADD = -lggi -lpthread -lgg


EXTRA_DIST = 3d.6 ggibench.h
