/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>

#include "download.h"
#include "input.h"
#include "manifest.h"

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s [option] command\n", argv[0]);
        return 1;
    }

    resolve_cmd(argc, argv);

    return 0;
}
