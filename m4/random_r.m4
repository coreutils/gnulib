# random_r.m4
# serial 7
dnl Copyright (C) 2008-2026 Free Software Foundation, Inc.
dnl This file is free software; the Free Software Foundation
dnl gives unlimited permission to copy and/or distribute it,
dnl with or without modifications, as long as this notice is preserved.
dnl This file is offered as-is, without any warranty.

AC_DEFUN([gl_FUNC_RANDOM_R],
[
  AC_REQUIRE([gl_STDLIB_H_DEFAULTS])
  AC_REQUIRE([AC_CANONICAL_HOST])

  AC_CHECK_HEADERS([random.h], [], [], [AC_INCLUDES_DEFAULT])

  AC_CHECK_TYPES([struct random_data],
    [], [HAVE_STRUCT_RANDOM_DATA=0],
    [[#include <stdlib.h>
      #if HAVE_RANDOM_H
      # include <random.h>
      #endif
    ]])

  dnl On AIX, these functions exist, but with different declarations.
  dnl Override them all.
  dnl On FreeBSD, libc.a contains three of these functions (random_r, srandom_r,
  dnl initstate_r), but libc.so doesn't. Therefore the result of
  dnl AC_CHECK_FUNCS([random_r]) depends on whether the compiler option
  dnl '-static' is used.  And these functions are not declared in the header
  dnl files; not even 'struct random_data' is defined in the header files.
  case "$host_os" in
    aix*)
      REPLACE_RANDOM_R=1
      ;;
    freebsd*)
      if test $HAVE_STRUCT_RANDOM_DATA = 1; then
        dnl 'struct random_data' is defined. Assume that random_r is declared.
        :
      else
        dnl 'struct random_data' is not defined. The platform's random_r
        dnl function, even if available at link time, is therefore useless.
        REPLACE_RANDOM_R=1
      fi
      ;;
    *)
      AC_CHECK_FUNCS([random_r])
      if test $ac_cv_func_random_r = no; then
        HAVE_RANDOM_R=0
      fi
      ;;
  esac
])

# Prerequisites of lib/random_r.c.
AC_DEFUN([gl_PREREQ_RANDOM_R], [
  :
])
