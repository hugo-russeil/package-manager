/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file package_management.h
 * @brief Provides management of installed packages.
 */

#ifndef PACKAGE_MANAGEMENT_H
#define PACKAGE_MANAGEMENT_H

/**
 * @brief Removes an installed package.
 * @param name Name of the package to remove.
 * @return 0 on success, -1 otherwise.
 */
int remove_package(char *name);

/**
 * @brief Lists installed packages.
 */
void list_packages(void);

#endif /* PACKAGE_MANAGEMENT_H */
