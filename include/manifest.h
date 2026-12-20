/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file manifest.h
 * @brief Define a package's manifest structure.
 */

#ifndef MANIFEST_H
#define MANIFEST_H

typedef struct {
    unsigned int major;
    unsigned int minor;
    unsigned int patch;
} version; /* TODO: add support for more (alphe, beta, rc...) ? */

typedef struct {
    char *name;     /* The package's name. */
    version ver;    /* The package's version. */
    char *path;     /* Path to fetch the package from (url). */
} manifest;

/**
 * @brief parses a manifest file.
 * @param path Path to the manifest file to parse.
 * @return An allocated manifest object containing the read data.
 */
manifest *parse_manifest(char *path);

#endif /* MANIFEST_H */
