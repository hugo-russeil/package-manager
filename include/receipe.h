/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file receipe.h
 * @brief Define a package's receip structure.
 */

#ifndef RECEIPE_H
#define RECEIPE_H

typedef struct {
    unsigned int major;
    unsigned int minor;
    unsigned int patch;
} version;

typedef struct {
    char *name;     /* The package's name. */
    version ver;    /* The package's version. */
    char *path;     /* Path to fetch the package from (url). */
} receipe;

/**
 * @brief parses a receipe file.
 * @param path Path to the receipe file to parse.
 * @return An allocated receipe object containing the read data.
 */
receipe *parse_receipe(char *path);

#endif /* RECEIPE_H */
