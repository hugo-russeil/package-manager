/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file string_handling.h
 * @brief Provides filenames/paths handling utilities.
 */

#ifndef STRING_HANDLING_H
#define STRING_HANDLING_H

/**
 * @brief Retrieves the package name from a URL.
 * @param[in] url The URL from which to extract the pkg name.
 * @param[out] out Output buffer to write the retrieved name to.
 * @param[in] out_size Size of the output buffer.
 * @return 0 in case of success, 1 otherwise.
 */
int url_filename(const char *url, char *out, size_t out_size);

/**
 * @brief Trims a package name at the first dash found.
 * @param[in,out] name The name to be trimmed.
 */
void trim_at_dash(char *name);

/**
 * @brief Creates a path by concatenating <dir>/<name>.
 * @param[in] dir Path of the directory to append a name to.
 * @param[in] name Name of the file to append at the end of the path.
 * @param[out] out Output buffer to write the path to.
 * @param[in] out_size Size of the output buffer.
 * @return 0 in case of success, 1 otherwise.
 */
int make_path(const char *dir, const char *name, char *out, size_t out_size);

#endif /* STRING_HANDLING_H */
