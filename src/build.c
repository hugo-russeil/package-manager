/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file build.c
 * @brief Implements package building process.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <dirent.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>
#include <errno.h>
#include <limits.h>

#include "build.h"
#include "file_handling.h"
#include "string_handling.h"

static int make(void) {
    printf("Building...\n");
    char *args[] = {
        "sh",
        "recipe",
        NULL
    };

    pid_t pid = fork();
    if (pid == 0) {
        execvp("sh", args);
        perror("execvp");
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);

    if(status) {
        fprintf(stderr, "Build failed.\n");
        return -1;
    } return 0;
}

static void register_build(const char *path, int level, FILE *out, recipe *rec) {
    DIR *d = opendir(path);
    if (d == NULL) return;
    struct dirent *dir;

    int printed = 0;
    char children[64][PATH_MAX];    /* TODO: Magic number. */
    int nchildren = 0;

    /* Stores prefix len. */
    static size_t root_len = 0;
    static int initialized = 0;
    if (!initialized) {
        root_len = strlen(path);
        initialized = 1;
    }

    if(level == 0) {    /* Register build version. */
        fprintf(
            out, 
            "#ver=%d.%d.%d\n",
            rec->ver->major,
            rec->ver->minor,
            rec->ver->patch
        );
    }

    while ((dir = readdir(d)) != NULL) {
        if (
            strcmp(dir->d_name, ".") == 0 ||
            strcmp(dir->d_name, "..") == 0
        ) continue;

        char d_path[PATH_MAX];
        snprintf(d_path, sizeof(d_path), "%s/%s", path, dir->d_name);

        struct stat st;
        if (lstat(d_path, &st) != 0) continue;   /* Skip broken symlinks. */

        if (S_ISDIR(st.st_mode)) {
            snprintf(children[nchildren++], PATH_MAX, "%s", d_path);
        } else {
            fprintf(out, "%s\n", d_path + root_len);
            printed = 1;
        }
    }
    closedir(d);

    if (!printed && nchildren == 0) {
        /* Empty directory: register it. */
        fprintf(out, "%s/\n", path + root_len);
    }

    for (int i = 0; i < nchildren; i++) {
        register_build(children[i], level + 1, out, rec);
    }

}

void build_pkg(recipe *rec, char *recipe) {

    if(extract(rec->file, rec->name)) return;
    remove(rec->file);

    if (recipe) {
        char dst[PATH_MAX];
        make_path(rec->name, "recipe", dst, sizeof dst);

        if (copy_file(recipe, dst) == -1) {
            fprintf(stderr, "Copy of recipe failed.\n");
        }
    }

    chdir(rec->name);
    make();
    chdir("..");
    remove_tree(rec->name);

    char reg_path[PATH_MAX];
    make_path("/var/db/pkg", rec->name, reg_path, sizeof reg_path);

    FILE *fp;
    fp = fopen(reg_path, "wb");
    if (!fp) {
        return;
    } register_build("/tmp/build", 0, fp, rec);
    fclose(fp);

    if(check_collisions_list(reg_path)) {
        fprintf(stderr, "Collisions detected. Aborting.\n");
        remove_tree("/tmp/build");
        return;
    }

    if (copy_from_list("/tmp/build", reg_path) == -1) {
        fprintf(stderr, "At least one copy failed.\n");
    }

    remove_tree("/tmp/build");
}
