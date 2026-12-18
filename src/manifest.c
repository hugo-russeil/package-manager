/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file manifest.c
 * @brief Implements manifest parsing.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#include "manifest.h"

static char *read_value(FILE *file, char const *target_key) {
    char line[256];
    char key[128];
    char val[128];

    while (fgets(line, sizeof line, file)) {
        if (sscanf(line, "%127[^=]=%127[^\n]", key, val) == 2) {
            if (!strcmp(key, target_key)) {
                return strdup(val);
            }
        }
    }

    return NULL;
}

manifest *parse_manifest(char *path) {
    FILE *fp;
    fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "Couldn't open %s\n", path);
        return NULL;
    }

    manifest *man = malloc(sizeof(manifest));

    man->name = read_value(fp, "FILE");
    if(!man->name) {
        fprintf(stderr, "Couldn't resolve FILE field from %s\n", path);
        return NULL;
    }

    man->path =  read_value(fp, "URL");
    if(!man->path) {
        fprintf(stderr, "Couldn't resolve URL field from %s\n", path);
        return NULL;
    }

    printf("%s\n", man->name);
    return man;
}
