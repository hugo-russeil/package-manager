/**
 * @file manifest.c
 * @brief Implements manifest parsing.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#include "manifest.h"

static char *read_string(FILE *file, char const *desired_name) { 
    char name[128];
    char val[128];

    while (fscanf(file, "%127[^=]=%127[^\n]%*c", name, val) == 2) {
        if (0 == strcmp(name, desired_name)) {
            return strdup(val);
        }
    }
    return NULL;
}

manifest *parse_manifest(char *path) {
    FILE *fp;
    fp = fopen(path, "r");
    if (!fp) {
        return NULL;
    }

    manifest *man = malloc(sizeof(manifest));

    man->name = read_string(fp, "name");
    man->path =  read_string(fp, "path");

    return man;
}
