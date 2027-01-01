/* Test of optimization of multithreaded code..
   Copyright (C) 2026-2027 Free Software Foundation, Inc.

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

/* Written by Bruno Haible <bruno@clisp.org>, 2026.  */

#include <config.h>

/* Specification.  */
#include "thread-optim.h"

#include "macros.h"

int
main ()
{
#ifdef _GL_MULTITHREADED_ALWAYS_TRUE
  ASSERT (gl_multithreaded ());
#else
  ASSERT (! gl_multithreaded ());
#endif

  return test_exit_status;
}
