/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file input.c
 * @brief Implements user input resolution.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#include "build.h"
#include "download.h"
#include "package_management.h"
#include "recipe.h"
#include "string_handling.h"

int resolve_cmd(int argc, char **argv) {
    if(!strcmp(argv[1], "install")) {
        if(geteuid()) {
            fprintf(stderr, "Install operations require root privileges.\n");
            return -1;
        }

        if (access(argv[2], F_OK) == 0) {   /* Check if argv[2] is a local file. */
            recipe *rec = parse_recipe(argv[2]);

            /* Check wether the package is already installed. */
            char path[PATH_MAX];
            make_path("/var/db/pkg", rec->name, path, sizeof path);
            if(access(path, F_OK) == 0) {
                printf("Package %s is already installed.\n", rec->name);
                printf("Do you wish to reinstall the package [y/N]: ");
                char line[MAX_INPUT];
                if(fgets(line, sizeof line, stdin) != NULL) {
                    if (line[0] == 'y' || line[0] == 'Y') {
                        if(remove_package(rec->name)) {
                            printf("Couldn't remove package %s.\n", rec->name);
                            return -1;
                        }
                    } else {
                        printf("Nothing to install. Aborting.\n");
                        return 0;
                    }
                }
            }

            /* Install package. */
            if(download_from_url(rec->path, rec->file)) {
                fprintf(stderr, "Download failed.\n");
                return -1;
            }
            for(int i = 0; i < rec->patches_count; i++) {
                char name[NAME_MAX];
                url_filename(rec->patches[i], name, sizeof name);
                if(download_from_url(rec->patches[i], name)) {
                    fprintf(stderr, "Download failed.\n");
                    return -1;
                }
            }
            build_pkg(rec, argv[2]);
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
