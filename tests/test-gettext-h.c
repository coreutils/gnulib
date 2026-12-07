/* Test of gettext.h convenience header.
   Copyright (C) 2024-2026 Free Software Foundation, Inc.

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

/* Written by Bruno Haible <bruno@clisp.org>, 2024.  */

#include <config.h>

#include "gettext.h"

#include <stdlib.h>
#include <string.h>

int
main (void)
{
  const char *s;

  textdomain ("tzlof");

  s = gettext ("some text");
  if (strcmp (s, "some text") != 0)
    return 1;

  s = pgettext ("menu", "some other text");
  if (strcmp (s, "some other text") != 0)
    return 1;

  /* Check the absence of a stack overflow, by using a msgid of length 9 GiB.
     (The default stack size is 8 MiB on most POSIX platforms, 2 MiB on Cygwin
     and mingw, and 1 MiB on MSVC.)  */
  {
    for (size_t i = 10; i <= 20; i++)
      {
        size_t n = 9UL << i;

        char *msgid = malloc (n + 1);
        if (msgid == NULL)
          break;
        memset (msgid, 'a', n);
        msgid[n] = '\0';

        s = pgettext_expr ("menu", msgid);
        if (!streq (s, msgid))
          return 2;

        free (msgid);
      }
  }

  return 0;
}
