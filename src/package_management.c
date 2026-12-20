/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file package_management.c
 * @brief
 */

#include <stddef.h>

#include "file_handling.h"
#include "package_management.h"
#include "string_handling.h"

int remove_package(char *name) {
    char reg_path[256];
    make_path("/var/lib/pkg", name, reg_path, sizeof reg_path);

    return remove_from_list(reg_path);
}
