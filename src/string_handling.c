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

int url_filename(const char *url, char *out, size_t out_size) {
    if (!url || !out || out_size == 0) return -1;

    const char *path_end = url + strlen(url);
    const char *q = strchr(url, '?');
    const char *h = strchr(url, '#');
    if (q && q < path_end) path_end = q;
    if (h && h < path_end) path_end = h;

    const char *slash = NULL;
    for (const char *p = url; p < path_end; p++)
        if (*p == '/')
            slash = p;

    const char *name = slash ? slash + 1 : url;
    size_t len = (size_t)(path_end - name);

    if (len == 0 || len >= out_size)
        return -1;

    memcpy(out, name, len);
    out[len] = '\0';
    return 0;
}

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
