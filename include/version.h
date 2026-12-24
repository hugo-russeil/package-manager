/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file version.h
 * @brief Define a package's version structure.
 */

#ifndef VERSION_H
#define VERSION_H

typedef struct {
    unsigned int major;
    unsigned int minor;
    unsigned int patch;
} version;

version *parse_version(char *ver_string);

/**
 * @brief Compares two version numbers.
 * @param[in] v1 First version to compare.
 * @param[in] v2 Second version to compare.
 * @return 1 if v1 > v2; -1 if v1 < v2; 0 if v1 == v2.
 */
int compare_versions(version *v1, version *v2);

#endif /* VERSION_H */
