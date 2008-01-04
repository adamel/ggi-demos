displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/edemo/display

EXTRA_LTLIBRARIES = X_edemo.la my_edemo.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggiedemo = ${top_builddir}/edemo/libedemo.la


X_edemo_la_LIBADD = ${displaydir}/X/libX_edemo.la ${libggiedemo}
X_edemo_la_SOURCES =
X_edemo_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

my_edemo_la_LIBADD = ${displaydir}/my/libmy_edemo.la ${libggiedemo}
my_edemo_la_SOURCES =
my_edemo_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/my/EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
