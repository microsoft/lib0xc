/*!
 * @file
 * Provides arc4random for FunOS.
 */
#include "0xc/std/api.h"
#include "0xc/std/int.h"
#include "0xc/std/string.h"

#include <stdint.h>
#include <stdlib.h>
#include <time.h>

// MARK: IWYU
#if TARGET_0XTEST
DECL_FUNC_4IWYU(arc4random);
#endif

// MARK: External Declarations

// MARK: Public
void
sdrand(
		void)
{
}


char *__cstr
rands(
		char *__counted_by(s_len) s,
		__unused size_t s_len,
		size_t n)
{
	const char map[] =
		"ABCDEFGHIJKLMNOPQRSTUVWXYZ"
		"abcdefghijklmnopqrstuvwxyz"
		"0123456789";
	const size_t map_cnt = strslen(map);
	size_t i = 0;

	for (i = 0; i < n; i++) {
		s[i] = map[arc4random() % map_cnt];
	}

	s[n] = 0;
	return __unsafe_null_terminated_from_indexable(s);
}
