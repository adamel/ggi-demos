ACLOCAL_AMFLAGS = -I m4

SUBDIRS = include display edemo display-shared demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libedemo.conf

DISTCLEANFILES = libedemo.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
