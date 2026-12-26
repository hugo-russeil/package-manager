/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file package_management.c
 * @brief
 */

#define _POSIX_C_SOURCE 200809L

#include <stddef.h>
#include <stdio.h>
#include <dirent.h>
#include <limits.h>

#include "file_handling.h"
#include "package_management.h"
#include "string_handling.h"

int remove_package(char *name) {
    char reg_path[PATH_MAX];
    make_path("/var/db/pkg", name, reg_path, sizeof reg_path);

    int res = remove_from_list(reg_path);
    remove(reg_path);
    return res;
}

void list_packages(void) {
    DIR *d = opendir("/var/db/pkg");
    if(d == NULL) return;
    struct dirent * dir;

    while ((dir = readdir(d)) != NULL) {
        if(dir->d_name[0] == '.') continue;

        if(dir->d_type != 4) {
            printf("%s\n", dir->d_name);
        }
    }
    closedir(d);
}
