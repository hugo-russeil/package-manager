AC_INIT([pkg], [0.0.1])
AC_CONFIG_HEADERS([config.h])
AC_CONFIG_FILES([Makefile])

AC_PROG_CC
AC_PROG_INSTALL

# libcurl detection
AC_ARG_ENABLE([libcurl],
  AS_HELP_STRING([--disable-libcurl], [Use Python subprocess instead of libcurl]),
  [], [enable_libcurl=yes])

AS_IF([test "x$enable_libcurl" != xno],
  [PKG_CHECK_MODULES([LIBCURL], [libcurl >= 7.0],
    [AC_DEFINE([HAVE_LIBCURL], [1], [Define if libcurl is available])],
    [AC_MSG_WARN([libcurl not found, falling back to Python])])
  ])

# python3 detection (needed if no libcurl)
AC_CHECK_PROG([PYTHON3], [python3], [python3], [no])
AS_IF([test "x$PYTHON3" = xno],
  [AC_MSG_ERROR([python3 required when libcurl is unavailable])])

AC_SUBST([LIBCURL_CFLAGS])
AC_SUBST([LIBCURL_LIBS])

# Should the produced binary be stripped ?
AC_ARG_ENABLE([strip],
  [AS_HELP_STRING([--enable-strip], [strip binaries on install])],
  [], [enable_strip=no])

AS_IF([test "x$enable_strip" = xyes],
  [INSTALL_PROGRAM_STRIP='$(INSTALL_PROGRAM) -s'],
  [INSTALL_PROGRAM_STRIP='$(INSTALL_PROGRAM)'])
AC_SUBST([INSTALL_PROGRAM_STRIP])


ac_default_prefix=/usr/local
AC_OUTPUT
