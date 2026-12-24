/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file version.c
 * @brief Implements version parsing.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <stdlib.h> 

#include "version.h"

version *parse_version(char *ver_string) {
    version *ver = malloc(sizeof(version));

    char *major = strtok(ver_string, " . ");
    char *minor = strtok(NULL, " . ");
    char *patch = strtok(NULL, " . ");
    if(major == NULL || minor == NULL || patch == NULL) return NULL;

    ver->major = atoi(major);
    ver->minor = atoi(minor);
    ver->patch = atoi(patch);
    return ver;
}

int compare_versions(version *v1, version *v2) {
    if(v1->major != v2->major) return (v1->major > v2->major) ? 1 : -1;
    if(v1->minor != v2->minor) return (v1->minor > v2->minor) ? 1 : -1;
    if(v1->patch != v2->patch) return (v1->patch > v2->patch) ? 1 : -1;
    return 0;
}
