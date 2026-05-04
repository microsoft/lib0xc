/*!
 * @copyright
 * Copyright (c) Microsoft Corporation.
 * Licensed under the MIT license.
 *
 * @header
 * Bounds-tracked string builder functions.
 */
#ifndef __ZX_STD_STR_BUILDER_H
#define __ZX_STD_STR_BUILDER_H

#include <0xc/std/api.h>

// IWYU pragma: begin_exports
#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
// IWYU pragma: end_exports

__API_HEADER_BEGIN(c, nonnull, single)

// MARK: Public

/*!
 * @typedef xc_str_builder_t
 * Wraps a statically-allocated character array to provide bounds-tracked
 * string building and concatenation.
 */
typedef struct {
    char *buffer;
    size_t capacity;
	size_t length;
} xc_str_builder_t;

/*!
 * @function xc_str_builder_init
 * Initializes the builder, wrapping an existing buffer safely.
 *
 * @param SB
 * The string builder instance to initialize.
 *
 * @param BUFFER
 * The statically-allocated destination buffer.
 *
 * @param CAPACITY
 * The total capacity of the buffer (including the null terminator).
 *
 * @result
 * Returns true if successfully initialized, false if arguments are invalid.
 */
bool xc_str_builder_init(
	xc_str_builder_t *sb, 
	char *buffer, 
	size_t capacity
);

/*!
 * @function xc_str_builder_append
 * Appends a null-terminated string to the builder.
 *
 * @param SB
 * The string builder instance.
 *
 * @param SUFFIX
 * The null-terminated string to append.
 *
 * @result
 * Returns true if the string was successfully appended. Returns false if the
 * operation would exceed the buffer's capacity.
 */
bool xc_str_builder_append(
	xc_str_builder_t *sb, 
	const char *suffix
);

/*!
 * @function xc_str_builder_appendf
 * Safely formats and appends data without silent truncation.
 *
 * @param SB
 * The string builder instance.
 *
 * @param FORMAT
 * The format string, followed by format arguments.
 *
 * @result
 * Returns true if the formatted string was completely appended. Returns false 
 * if truncation occurred or arguments were invalid, leaving the buffer intact.
 */
bool xc_str_builder_appendf(
	xc_str_builder_t *sb, 
	const char *format, 
	...
);

/*!
 * @function xc_str_builder_append_char
 * Appends a single character safely using O(1) performance.
 *
 * @param SB
 * The string builder instance.
 *
 * @param C
 * The character to append.
 *
 * @result
 * Returns true if the character was appended, false if capacity was exceeded.
 */
bool xc_str_builder_append_char(
	xc_str_builder_t *sb, 
	char c
);

/*!
 * @function xc_str_builder_clear
 * Resets the string builder length to 0, allowing reuse of the buffer.
 *
 * @param SB
 * The string builder instance.
 */
void xc_str_builder_clear(
	xc_str_builder_t *sb
);

/*!
 * @function xc_str_builder_truncate
 * Safely shortens the string to the specified length.
 *
 * @param SB
 * The string builder instance.
 *
 * @param NEW_LENGTH
 * The length to shorten the string to.
 *
 * @result
 * Returns true on success, false if the new length exceeds current length.
 */
bool xc_str_builder_truncate(
	xc_str_builder_t *sb, 
	size_t new_length
);

__API_HEADER_END(c, nonnull, single)

#endif // __ZX_STD_STR_BUILDER_H