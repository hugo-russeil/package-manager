/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file recipe.h
 * @brief Define a package's recipe structure.
 */

#ifndef RECIPE_H
#define RECIPE_H

typedef struct {
    unsigned int major;
    unsigned int minor;
    unsigned int patch;
} version;

typedef struct {
    version ver;        /* The package's version. */
    char *name;         /* The package's name. */
    char *file;         /* The tarball file name. */
    char *path;         /* Path to fetch the package from (url). */
    char **patches;     /* Paths to required patches, if any. */
    int patches_count;  /* Number of required patches. */
} recipe;

/**
 * @brief parses a recipe file.
 * @param path Path to the recipe file to parse.
 * @return An allocated recipe object containing the read data.
 */
recipe *parse_recipe(char *path);

#endif /* RECIPE_H */
