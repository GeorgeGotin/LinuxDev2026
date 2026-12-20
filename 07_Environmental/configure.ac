AC_INIT([rhasher], [1.0])
AM_INIT_AUTOMAKE([foreign])
AC_CONFIG_SRCDIR([rhasher.c])
AC_CONFIG_HEADERS([config.h])

AC_PROG_CC

AC_CHECK_HEADER([rhash.h], [],
    [AC_MSG_ERROR([rhash.h is required])])

AC_CHECK_LIB([rhash], [rhash_msg], [],
    [AC_MSG_ERROR([librhash is required])])

AC_ARG_WITH([readline],
    [AS_HELP_STRING([--without-readline], [Build without Readline])])

AS_IF([test "$with_readline" != "no"], [
    AC_CHECK_HEADER([readline/readline.h], [
        AC_CHECK_LIB([readline], [readline])
    ])
])

AC_CONFIG_FILES([Makefile])
AC_OUTPUT