/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file input.c
 * @brief Implements user input resolution.
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "build.h"
#include "download.h"

int resolve_cmd(int argc, char **argv) {
    if(!strcmp(argv[1], "install")) {
        if(geteuid) {
            fprintf(stderr, "Install operations require root privileges.\n");
            return 1;
        }

        manifest *man = parse_manifest(argv[2]);
        if(!man) return 1;

        if(download_from_url(man->path, man->name)) {
            fprintf(stderr, "Download failed.\n");
            return 1;
        }

        build_pkg(man->name);
    }

    else if(!strcmp(argv[1], "remove")) {
        if(geteuid) {
            fprintf(stderr, "Remove operations require root privileges.\n");
            return 1;
        }
    }

    return 0;
}
