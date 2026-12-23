/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file_handling.h
 * @brief Exposes file handling utilities.
 */

#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

/**
 * @brief Extracts a tarball by calling tar.
 * @param path Path to the tarball to extract.
 * @param name Name to give the output directory.
 * @return 0 if tar succeeds, -1 otherwise.
 */
int extract(char *path, char *name);

/**
 * @brief Recursively removes a directory and its content.
 * @param path Path to the directory to remove.
 * @return 0 in case of success, -1 otherwise.
 */
int remove_tree(const char *path);

/**
 * @brief Copies a file from src to dest, preserving all metadata.
 * @param src Path to the file to copy.
 * @param dst Path to the target location.
 * @return 0 in case of success, -1 otherwise.
 */
int copy_file(const char *src, const char *dst);

/**
 * @brief
 *      Reads a list of files, and copies every file from
 *      the staging area to their listed destination.
 * @param prefix Path to the place to copy the file from (staging area).
 * @param list_path Path to the list of files to copy.
 * @return 0 in case of success, -1 otherwise.
 */
int copy_from_list(const char *prefix, const char *list_path);

/**
 * @brief Reads a list of files, and removes all of them.
 * @param list_path Path to the list of files to remove.
 * @return 0 in case of success, -1 otherwise.
 */
int remove_from_list(const char *list_path);

/**
 * @brief Reads a list of files, and checks if any of them already exist.
 * @param list_path Path to the list of files to check.
 * @return 0 if no collision, -1 otherwise.
 */
int check_collisions_list(const char *list_path);

#endif /* FILE_HANDLING_H */
