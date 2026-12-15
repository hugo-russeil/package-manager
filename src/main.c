/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "download.h"
#include "manifest.h"

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <url> <dest>\n", argv[0]);
        return 1;
    }

    if(!strcmp(argv[1], "install")) {
        manifest *man = parse_manifest(argv[2]);
        download_from_url(man->path, man->name);
    }

    return 0;
}
