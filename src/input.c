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
#include "package_management.h"
#include "receipe.h"
#include "string_handling.h"

int resolve_cmd(int argc, char **argv) {
    if(!strcmp(argv[1], "install")) {
        if(geteuid()) {
            fprintf(stderr, "Install operations require root privileges.\n");
            return -1;
        }

        if (!access(argv[2], F_OK)) {   /* Check if argv[2] is a local file. */
            receipe *rec = parse_receipe(argv[2]);

            if(download_from_url(rec->path, rec->name)) {
                fprintf(stderr, "Download failed.\n");
                return -1;
            }
            build_pkg(rec->name, argv[2]);
        } else {
            fprintf(stderr, "Couldn't find %s.\n", argv[2]);
        }
    }

    else if(!strcmp(argv[1], "remove")) {
        if(geteuid()) {
            fprintf(stderr, "Remove operations require root privileges.\n");
            return -1;
        }
        if(remove_package(argv[2])) {
            printf("Couldn't remove package %s.\n", argv[2]);
        } else printf("Successfully removed package %s.\n", argv[2]);
    }

    else if(!strcmp(argv[1], "list")) {
        list_packages();
    }

    return 0;
}
