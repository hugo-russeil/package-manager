/**
 * @file file_handling.h
 * @brief
 */


int remove_tree(const char *path);

int copy_file(const char *src, const char *dst);

int copy_from_list(const char *prefix, const char *list_path);

int remove_from_list(const char *list_path);
