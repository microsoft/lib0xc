/*!
 * @copyright
 * Copyright (c) Microsoft Corporation.
 * Licensed under the MIT license.
 */

#include "str_builder.h"
#include <stdio.h>
#include <string.h> 

bool xc_str_builder_init(
    xc_str_builder_t *sb,
    char *buffer,
    size_t capacity )   
{ 
    if (!sb || !buffer || !capacity) {
        return false;
    }

    sb->buffer = buffer;
    sb->capacity = capacity;
    sb->length = 0;
    sb->buffer[0] = '\0';

    return true;
}

bool xc_str_builder_append(
    xc_str_builder_t *sb, 
    const char *suffix ) 
{
    if (!sb || !suffix) {
        return false;
    }

    size_t suffix_len = strlen(suffix);
    if (sb->length + suffix_len >= sb->capacity) {
        return false;
    }

    memcpy(sb->buffer + sb->length, suffix, suffix_len);
    sb->length += suffix_len;
    sb->buffer[sb->length] = '\0';

    return true;
}

bool xc_str_builder_appendf(
    xc_str_builder_t *sb,
    const char *format,
    ... ) 
{
    if (!sb || !format) {
        return false;
    }

    size_t remaining = sb->capacity - sb->length;
    if (!remaining) {
        return false;
    }

    va_list args;
    va_start(args, format);
        
    int written = vsnprintf(sb->buffer + sb->length, remaining, format, args);
        
    va_end(args);
        
    if (written < 0) {
        return false;
    }
    
    // If it truncated, UNDO the partial write!
    if ((size_t)written >= remaining) {
        sb->buffer[sb->length] = '\0';
        return false;
    }
        
    sb->length += (size_t)written;
        
    return true;
}

bool xc_str_builder_append_char(
    xc_str_builder_t *sb,
    char c ) 
{
    if (!sb) {
        return false;
    }

    if (sb->length + 1 >= sb->capacity) {
        return false;
    }

    sb->buffer[sb->length] = c;
    sb->length++;
    sb->buffer[sb->length] = '\0';

    return true;
}

void xc_str_builder_clear(
    xc_str_builder_t *sb ) 
{
    if (!sb) {
        return;
    }

    sb->length = 0;
    sb->buffer[0] = '\0';
}

bool xc_str_builder_truncate(
    xc_str_builder_t *sb,
    size_t new_length ) 
{
    if (!sb) {
        return false;
    }

    if (new_length > sb->length) {
        return false;
    }

    sb->length = new_length;
    sb->buffer[sb->length] = '\0';

    return true;
}