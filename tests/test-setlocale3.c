/* Test of setting the current locale.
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

#include <config.h>

#include <locale.h>

#include "macros.h"

/* Check that locales with weird encodings are rejected.
   To make this test effective on a glibc system, do these preparation steps
   as root:
     # localedef -i en_US -f EBCDIC-US en_US.EBCDIC-US
     # localedef -i vi_VN -f CP1258 vi_VN.CP1258
     # localedef -i vi_VN -f TCVN5712-1 vi_VN.TCVN5712-1
     # localedef -i ja_JP -f SHIFT_JIS ja_JP.SHIFT_JIS
     # localedef -i ja_JP -f SHIFT_JISX0213 ja_JP.SHIFT_JISX0213
     # localedef -i ko_KR -f JOHAB ko_KR.JOHAB
     # localedef -i zh_HK -f BIG5-HKSCS zh_HK.BIG5-HKSCS
     # localedef -i ja_JP -f EUC-JISX0213 ja_JP.EUC-JISX0213
     # localedef -i ta_IN -f TSCII ta_IN.TSCII
     # localedef -i yi_US -f CP1255 yi_US.CP1255
 */

int
main ()
{
  const char *ret;

  /* Check encodings that are not ASCII compatible.  */
  ret = setlocale (LC_ALL, "en_US.EBCDIC-US");
  ASSERT (ret == NULL);
  ret = setlocale (LC_ALL, "vi_VN.CP1258");
  /* Cygwin has a working vi_VN.CP1258 locale.  It has a 1:1 character mapping.
     Its wchar_t values are Unicode characters.  For byte sequences such as
     0x41 0xD2 it produces decomposed Unicode character sequences; this
     shouldn't be a problem in practice.
     Similarly, native Windows has a working Vietnamese_Vietnam.1258 locale.  */
#if !(defined __CYGWIN__ || (defined _WIN32 && !defined __CYGWIN))
  ASSERT (ret == NULL);
#endif
  ret = setlocale (LC_ALL, "vi_VN.TCVN5712-1");
  ASSERT (ret == NULL);
  ret = setlocale (LC_ALL, "ja_JP.SHIFT_JIS");
  ASSERT (ret == NULL);
  ret = setlocale (LC_ALL, "ja_JP.SHIFT_JISX0213");
  ASSERT (ret == NULL);
  ret = setlocale (LC_ALL, "ko_KR.JOHAB");
  ASSERT (ret == NULL);

  /* Check encodings where a single multibyte sequence corresponds to a sequence
     of two or more Unicode characters.  */
  ret = setlocale (LC_ALL, "zh_HK.BIG5-HKSCS");
  /* Old glibc versions, like glibc 2.5, implemented BIG5-HKSCS as BIG5.
     NetBSD and Solaris have working zh_HK.BIG5-HKSCS locales.
     Their wchar_t values are not Unicode characters.  */
#if !((__GLIBC__ == 2 && __GLIBC_MINOR__ < 12) \
      || defined __NetBSD__ || defined __sun)
  ASSERT (ret == NULL);
#endif
  ret = setlocale (LC_ALL, "ja_JP.EUC-JISX0213");
  ASSERT (ret == NULL);
  ret = setlocale (LC_ALL, "ta_IN.TSCII");
  ASSERT (ret == NULL);

  /* Check encodings where some multibyte sequence corresponds to a Unicode
     character and some multibyte sequence that continues it makes it map to
     a different Unicode character.  */
  ret = setlocale (LC_ALL, "yi_US.CP1255");
  ASSERT (ret == NULL);

  return test_exit_status;
}
