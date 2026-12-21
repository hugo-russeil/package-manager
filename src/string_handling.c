/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file string_handling.c
 * @brief Implements filenames/paths handling utilities.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "string_handling.h"

void trim_at_dash(char *name) {
    if (!name) return;

    char *dash = strchr(name, '-');
    if (dash) *dash = '\0';
}

int make_path(const char *dir, const char *name, char *out, size_t out_size) {
    int n = snprintf(out, out_size, "%s/%s", dir, name);
    if (n < 0 || (size_t)n >= out_size)
        return -1;
    return 0;
}
