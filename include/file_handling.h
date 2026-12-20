/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file_handling.h
 * @brief
 */

#ifndef FILE_HANDLING_H
#define FILE_HANDLING_H

int extract(char *path, char *name);

int remove_tree(const char *path);

int copy_file(const char *src, const char *dst);

int copy_from_list(const char *prefix, const char *list_path);

int remove_from_list(const char *list_path);

#endif /* FILE_HANDLING_H */
