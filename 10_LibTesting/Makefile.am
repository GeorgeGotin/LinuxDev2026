lib_LTLIBRARIES = libbuf.la
libbuf_la_SOURCES = buf.c
libbuf_la_LDFLAGS = -version-info 0:0:0

include_HEADERS = buf.h

check_PROGRAMS = tests
TESTS = tests

tests_SOURCES = tests.c
tests_CFLAGS = $(CHECK_CFLAGS)
tests_LDADD = libbuf.la $(CHECK_LIBS)

EXTRA_DIST = UNLICENSE
CLEANFILES = *.gcno *.gcda *.gcov .libs/*.gcno .libs/*.gcda

coverage:
	$(MAKE) clean
	CK_FORK=no $(MAKE) check CFLAGS="-O0 -g --coverage" LDFLAGS="--coverage"
	gcov -o .libs buf.c

.PHONY: coverage