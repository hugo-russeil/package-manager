/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#include <stdio.h>

#include "download.h"

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <url> <dest>\n", argv[0]);
        return 1;
    }

    download_from_url(argv[1], argv[2]);
    
    return 0;
}
