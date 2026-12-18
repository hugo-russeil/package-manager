/**
 * @file build.c
 * @brief Implements package building process.
 */

#define _POSIX_C_SOURCE 200809L

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "build.h"

static int extract(char *path) {
    mkdir("build", 0777);

    char *args[] = {
        "tar", "xvf",
        path, "-C",
        "build",
        "--strip-components=1",
        NULL
    };

    pid_t pid = fork();
    if (pid == 0) {
        execvp("tar", args);
        perror("execvp");
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);

    if(status) {
        fprintf(stderr, "Couldn't open up %s.\n", path);
        return 1;
    } return 0;
}

static int remove_tree(const char *path) {
    struct stat st;
    if (lstat(path, &st) != 0) return -1;

    if (!S_ISDIR(st.st_mode))
        return unlink(path);

    DIR *d = opendir(path);
    if (!d) return -1;

    struct dirent *entry;
    int ret = 0;
    while ((entry = readdir(d)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        size_t len = strlen(path) + strlen(entry->d_name) + 2;
        char *full = malloc(len);
        snprintf(full, len, "%s/%s", path, entry->d_name);

        if (remove_tree(full) != 0)
            ret = -1;
        free(full);
    }
    closedir(d);

    return ret == 0 ? rmdir(path) : -1;
}

static int check_build_target(void) {
    printf("Checking for a build target...\n");
    char *args[] = {
        "make", "-n",
        "install",
        NULL
    };

    pid_t pid = fork();
    if (pid == 0) {
        execvp("make", args);
        perror("execvp");
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);

    if(status) {
        fprintf(stderr, "No make install target found.\n");
        return 1;
    } return 0;
}

static int make(void) {
    printf("Building...\n");
    char *args[] = {
        "make", 
        "DESTDIR=/tmp/build",
        "install",
        NULL
    };

    pid_t pid = fork();
    if (pid == 0) {
        execvp("make", args);
        perror("execvp");
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);

    if(status) {
        fprintf(stderr, "Build failed.\n");
        return 1;
    } return 0;
}

static void register_build(const char *path, int level, FILE *out) {
    DIR *d = opendir(path);
    if (d == NULL) return;
    struct dirent *dir;

    int printed = 0;
    char children[64][1024];
    int nchildren = 0;

    /* Stores prefix len. */
    static size_t root_len = 0;
    static int initialized = 0;
    if (!initialized) {
        root_len = strlen(path);
        initialized = 1;
    }

    while ((dir = readdir(d)) != NULL) {
        if (dir->d_name[0] == '.') continue;

        char d_path[1024];
        snprintf(d_path, sizeof(d_path), "%s/%s", path, dir->d_name);

        struct stat st;
        if (lstat(d_path, &st) != 0) continue;   /* skip broken symlinks */

        if (S_ISDIR(st.st_mode)) {
            snprintf(children[nchildren++], 1024, "%s", d_path);
        } else {
            fprintf(out, "%s\n", d_path + root_len);
            printed = 1;
        }
    }
    closedir(d);

    if (!printed && nchildren == 0) {
        /* empty directory: register it */
        fprintf(out, "%s/\n", path + root_len);
    }

    for (int i = 0; i < nchildren; i++) {
        register_build(children[i], level + 1, out);
    }

}

void build_pkg(char *path) {
    extract(path);
    remove(path);
    chdir("build");
    if(check_build_target()) return;
    make();
    chdir("..");
    remove_tree("build");

    FILE *fp;
    fp = fopen("./pack", "wb");
    if (!fp) {
        return;
    } register_build("/tmp/build", 0, fp);

    /* Copy over to /usr */
}
