/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file build.c
 * @brief Exposes pkg building.
 * 
 */

#ifndef BUILD_H
#define BUILD_H

#include "receipe.h"

void build_pkg(receipe *rec, char *receipe);

#endif /* BUILD_H */
