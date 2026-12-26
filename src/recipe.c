/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file recipe.c
 * @brief Implements recipe parsing.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

#include "recipe.h"

static char *read_value(FILE *file, char const *target_key) {
    char line[MAX_INPUT];
    char key[MAX_INPUT];
    char val[MAX_INPUT];

    while (fgets(line, sizeof line, file)) {
        if (sscanf(line, "%127[^=]=%127[^\n]", key, val) == 2) {
            if (!strcmp(key, target_key)) {
                return strdup(val);
            }
        }
    }

    return NULL;
}

recipe *parse_recipe(char *path) {
    FILE *fp;
    fp = fopen(path, "r");
    if (!fp) {
        fprintf(stderr, "Couldn't open %s\n", path);
        return NULL;
    }

    recipe *rec = malloc(sizeof(recipe));

    char *version = read_value(fp, "VERSION");
    rec->ver = parse_version(version);
    if(!rec->ver) {
        fprintf(stderr, "Couldn't resolve VERSION field from %s\n", path);
        return NULL;
    }

    rec->name = read_value(fp, "NAME");
    if(!rec->name) {
        fprintf(stderr, "Couldn't resolve NAME field from %s\n", path);
        return NULL;
    }

    rec->file = read_value(fp, "FILE");
    if(!rec->file) {
        fprintf(stderr, "Couldn't resolve FILE field from %s\n", path);
        return NULL;
    }

    rec->path =  read_value(fp, "URL");
    if(!rec->path) {
        fprintf(stderr, "Couldn't resolve URL field from %s\n", path);
        return NULL;
    }

    rec->patches = NULL;
    rec->patches_count = 0;
    char *patch;

    while((patch = read_value(fp, "PATCH")) != NULL) {
        rec->patches = realloc(
            rec->patches,
            (sizeof *rec->patches) * (rec->patches_count + 1)
        );
        rec->patches[rec->patches_count++] = patch;
    }

    printf("%s\n", rec->name);
    return rec;
}
