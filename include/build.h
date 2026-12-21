/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file build.c
 * @brief Exposes pkg building.
 * 
 */

#ifndef BUILD_H
#define BUILD_H

#include "recipe.h"

void build_pkg(recipe *rec, char *recipe);

#endif /* BUILD_H */
