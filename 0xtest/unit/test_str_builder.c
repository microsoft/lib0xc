/*!
 * @copyright
 * Copyright (c) Microsoft Corporation.
 * Licensed under the MIT license.
 */

#include "0xc/std/str_builder.h"
#include "0xc/sys/check.h"
#include "0xc/sys/unit.h"

#include <string.h>

static void
UNIT_TEST_FUNC(str_builder_init)(
        __unused const unit_t *un)
{
    char buff[10] = "";
    xc_str_builder_t sb;
    bool result = false;

    result = xc_str_builder_init(&sb, buff, sizeof(buff));
    checkint("valid initialization succeeds", result, true);
    checkint("length is initialized to 0", sb.length, 0);
    checkint("capacity is correctly set", sb.capacity, 10);

    result = xc_str_builder_init(NULL, buff, 10);
    checkint("null builder fails safely", result, false);

    result = xc_str_builder_init(&sb, NULL, 10);
    checkint("null buffer fails safely", result, false);

    result = xc_str_builder_init(&sb, buff, 0);
    checkint("zero capacity fails safely", result, false);
}

static void
UNIT_TEST_FUNC(str_builder_append_overflow)(
        __unused const unit_t *un)
{
    char buff[12] = "";
    xc_str_builder_t sb;
    bool result = false;

    xc_str_builder_init(&sb, buff, sizeof(buff));

    result = xc_str_builder_append(&sb, "Hello");
    checkint("normal append succeeds", result, true);
    checkint("length updated correctly", sb.length, 5);
    checkcstr("buffer contains Hello", sb.buffer, "Hello");

    result = xc_str_builder_append(&sb, " World");
    checkint("second append succeeds", result, true);
    checkint("length updated to 11", sb.length, 11);
    checkcstr("buffer contains Hello World", sb.buffer, "Hello World");

    /* OVERFLOW TEST: Capacity is 12. Length is 11. */
    result = xc_str_builder_append(&sb, "!");
    checkint("overflow append fails safely", result, false);
    checkint("length remains 11", sb.length, 11);
    checkcstr("buffer untouched by overflow", sb.buffer, "Hello World");
}

static void
UNIT_TEST_FUNC(str_builder_format_truncation)(
        __unused const unit_t *un)
{
    char buff[16] = "";
    xc_str_builder_t sb;
    bool result = false;

    xc_str_builder_init(&sb, buff, sizeof(buff));

    result = xc_str_builder_appendf(&sb, "Age: %d", 25);
    checkint("formatted append succeeds", result, true);
    checkcstr("buffer formatted correctly", sb.buffer, "Age: 25");

    /* TRUNCATION TEST: Try to format a string that exceeds remaining space */
    result = xc_str_builder_appendf(&sb, " is a very long string");
    checkint("truncating format fails safely", result, false);
    checkcstr("buffer untouched by truncation", sb.buffer, "Age: 25");
}

UNIT_TEST(str_builder_init);
UNIT_TEST(str_builder_append_overflow);
UNIT_TEST(str_builder_format_truncation);