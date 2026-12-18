/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file download.h
 * @brief Exposes downloading functionality.
 */

#ifndef DOWNLOAD_H
#define DOWNLOAD_H

/**
 * @brief Downloads a file from the provided url at the specified path.
 * @param url The URL to the file to download.
 * @param target_path The path at which to save the file on disk.
 * @return 0 if the download succeeds, 1 otherwise.
 */
int download_from_url(char* url, char* target_path);

#endif /* DOWNLOAD_H */
