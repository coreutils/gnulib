/* Test of snprintf() function.
   Copyright (C) 2007-2026 Free Software Foundation, Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* Written by Bruno Haible <bruno@clisp.org>, 2007.  */

#include <config.h>

#include <stdio.h>

#include "signature.h"
SIGNATURE_CHECK (snprintf, int, (char *, size_t, char const *, ...));

#include <locale.h>
#include <string.h>
#include <wchar.h>

#include "macros.h"

#if defined _WIN32 && !defined __CYGWIN__
# define LOCALE1 "English_United States.1252"
#else
# define LOCALE1 "en_US.UTF-8"
#endif

int
main ()
{
  char buf[8];
  int retval;

  retval = snprintf (NULL, 0, "%d", 12345);
  ASSERT (retval == 5);

  for (int size = 0; size <= 8; size++)
    {
      memcpy (buf, "DEADBEEF", 8);
      retval = snprintf (buf, size, "%d", 12345);
      ASSERT (retval == 5);
      if (size < 6)
        {
          if (size > 0)
            {
              ASSERT (memeq (buf, "12345", size - 1));
              ASSERT (buf[size - 1] == '\0' || buf[size - 1] == '0' + size);
            }
#if !CHECK_SNPRINTF_POSIX
          if (size > 0)
#endif
            ASSERT (memeq (buf + size, &"DEADBEEF"[size], 8 - size));
        }
      else
        {
          ASSERT (memeq (buf, "12345\0EF", 8));
        }
    }

  /* Test the support of the POSIX/XSI format strings with positions.  */
  {
    char result[100];
    retval = snprintf (result, sizeof (result), "%2$d %1$d", 33, 55);
    ASSERT (streq (result, "55 33"));
    ASSERT (retval == strlen (result));
  }

  /* Tell GCC not to warn here.  */
#if (defined __clang__ ? __clang_major__ >= 18 : __GNUC__ >= 7)
# pragma GCC diagnostic ignored "-Wformat-truncation"
#endif

  /* Check that in case of failure, the output buffer is NUL-terminated.
     This is not required by ISO C nor by POSIX, but is common behaviour across
     all platforms except, in some cases, native Windows with MSVCRT.
     This property is useful for applications that (mistakenly) don't check
     the return value of snprintf() and take the contents of the output buffer
     anyway.  */
  const wchar_t invalid[2] = { 0x8FFFFFFE, 0 };
  {
    char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
    retval = snprintf (result, 20, "xyz%50ls", invalid);
    ASSERT (retval == -1);
    ASSERT (strlen (result) < 20);
  }
  {
    char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
    retval = snprintf (result, 20, "xyz%50d%50ls", 42, invalid);
    ASSERT (retval == -1);
    ASSERT (strlen (result) < 20);
  }
  {
    char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
    retval = snprintf (result, 20, "xyz%50ls%50d", invalid, 42);
    ASSERT (retval == -1);
    ASSERT (strlen (result) < 20);
  }
#if !(defined __sun || defined __CYGWIN__)
  /* Likewise in a locale other than the "C" locale.  */
  if (setlocale (LC_ALL, LOCALE1) != NULL)
    {
      {
        char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
        retval = snprintf (result, 20, "xyz%50ls", invalid);
        ASSERT (retval == -1);
        ASSERT (strlen (result) < 20);
      }
      {
        char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
        retval = snprintf (result, 20, "xyz%50d%50ls", 42, invalid);
        ASSERT (retval == -1);
        ASSERT (strlen (result) < 20);
      }
      {
        char result[20+1] = "xxxxxxxxxxxxxxxxxxxx";
        retval = snprintf (result, 20, "xyz%50ls%50d", invalid, 42);
        ASSERT (retval == -1);
        ASSERT (strlen (result) < 20);
      }
    }
#endif

  return test_exit_status;
}
