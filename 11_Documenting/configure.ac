AC_INIT([guesser], [1.0])
AC_CONFIG_SRCDIR([guesser.c])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIRS([m4])
AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_HEADERS([config.h])

AC_PROG_CC
AM_GNU_GETTEXT([external])
AM_GNU_GETTEXT_REQUIRE_VERSION([0.21])

AC_PATH_PROG([DOXYGEN], [doxygen])
AC_PATH_PROG([HELP2MAN], [help2man])
AS_IF([test -z "$DOXYGEN"], [AC_MSG_ERROR([doxygen is required])])
AS_IF([test -z "$HELP2MAN"], [AC_MSG_ERROR([help2man is required])])

AC_CONFIG_FILES([Makefile po/Makefile.in Doxyfile])
AC_OUTPUT