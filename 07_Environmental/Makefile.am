bin_PROGRAMS = rhasher
rhasher_SOURCES = rhasher.c

TESTS = test.sh
EXTRA_DIST = test.sh

maintainer-clean-local:
	rm -rf autom4te.cache .deps
	rm -f aclocal.m4 configure config.h.in Makefile.in
	rm -f compile depcomp install-sh missing test-driver
	rm -f config.h.in~ configure~ $(PACKAGE)-$(VERSION).tar.gz install-sh~