/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file build.c
 * @brief Exposes pkg building.
 * 
 */

#ifndef BUILD_H
#define BUILD_H

#include "recipe.h"

/**
 * @brief Builds a package from a recipe.
 * @param rec Pointer to the recipe object.
 * @param recipe Path to the recipe file.
 */
void build_pkg(recipe *rec, char *recipe);

#endif /* BUILD_H */
