/**
 * @file input.c
 * @brief Implements user input resolution.
 */

#include <string.h>

#include "download.h"
#include "manifest.h"

int resolve_cmd(int argc, char **argv) {
    if(!strcmp(argv[1], "install")) {
        manifest *man = parse_manifest(argv[2]);
        download_from_url(man->path, man->name);
    }
    return 0;
}
