/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file file_handling.c
 * @brief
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

#include "file_handling.h"

int extract(char *path, char* name) {
    mkdir(name, 0777);

    char *args[] = {
        "tar", "xvf",
        path, "-C",
        name,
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
        return -1;
    } return 0;
}

int remove_tree(const char *path) {
    struct stat st;
    if (lstat(path, &st) != 0) return -1;

    if (!S_ISDIR(st.st_mode))
        return remove(path);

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

int copy_file(const char *src, const char *dst) {
    struct stat st;

    if (lstat(src, &st) == -1) {
        perror("lstat");
        return -1;
    }

    if (S_ISLNK(st.st_mode)) {
        char target[PATH_MAX];
        ssize_t len = readlink(src, target, sizeof target - 1);
        if (len == -1) {
            perror("readlink");
            return -1;
        }
        target[len] = '\0';
        unlink(dst);
        if (symlink(target, dst) == -1) {
            perror("symlink");
            return -1;
        }
        if (lchown(dst, st.st_uid, st.st_gid) == -1) perror("lchown");
        return 0;
    }

    int in = open(src, O_RDONLY);
    if (in == -1) {
        perror("open src");
        return -1;
    }

    unlink(dst);

    int out = open(dst, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (out == -1) {
        perror("open dst");
        close(in); return -1;
    }

    char buf[65536];    /* TODO : Magic number. */
    ssize_t n;
    while ((n = read(in, buf, sizeof buf)) > 0) {
        size_t written = 0;
        while (written < (size_t)n) {
            ssize_t w = write(out, buf + written, (size_t)n - written);
            if (w == -1) {
                perror("write");
                close(in);
                close(out);
                return -1;
            }
            written += (size_t)w;
        }
    }
    if (n == -1) {
        perror("read");
        close(in);
        close(out);
        return -1;
    }

    if (fchown(out, st.st_uid, st.st_gid) == -1) {
        perror("fchown");
        st.st_mode &= ~(S_ISUID | S_ISGID);
    }
    if (fchmod(out, st.st_mode & 07777) == -1) perror("fchmod");

    struct timespec times[2] = {
        { st.st_atim.tv_sec, st.st_atim.tv_nsec },
        { st.st_mtim.tv_sec, st.st_mtim.tv_nsec }
    };
    if (futimens(out, times) == -1) perror("futimens");

    close(in);
    if (close(out) == -1) {
        perror("close out");
        return -1;
    }
    return 0;
}

int copy_from_list(const char *prefix, const char *list_path) {
    FILE *fp = fopen(list_path, "r");
    if (fp == NULL) { perror("fopen list"); return -1; }

    char line[PATH_MAX];
    int failures = 0;

    while (fgets(line, sizeof line, fp) != NULL) {
        /* strip trailing newline / carriage return */
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) continue;         /* Skip blank lines. */
        if (line[0] == '#') continue;    /* Skip comments. */

        /* build source path: "<prefix>/<line>" */
        char src[PATH_MAX * 2];
        int n = snprintf(src, sizeof src, "%s%s", prefix, line);
        if (n < 0 || (size_t)n >= sizeof src) {
            fprintf(stderr, "path too long: %s/%s\n", prefix, line);
            failures++;
            continue;
        }

        printf("Copying %s --> %s\n", src, line);
        if (copy_file(src, line) == -1) {
            fprintf(stderr, "failed to copy %s --> %s: %s\n",
                    src, line, strerror(errno));
            failures++;
        }
    }

    if (ferror(fp)) { perror("fgets"); failures++; }
    fclose(fp);
    return failures ? -1 : 0;
}

int remove_from_list(const char *list_path) {
    FILE *fp = fopen(list_path, "r");
    if (fp == NULL) { perror("fopen list"); return -1; }

    char line[PATH_MAX];
    int failures = 0;

    while (fgets(line, sizeof line, fp) != NULL) {
        /* strip trailing newline / carriage return */
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) continue;         /* Skip blank lines. */
        if (line[0] == '#') continue;    /* Skip comments. */

        struct stat st;
        if (lstat(line, &st) == -1) {
            if (errno == ENOENT) {
                printf("Skipping %s (already absent)\n", line);
                continue;
            }
            fprintf(stderr, "lstat %s: %s\n", line, strerror(errno));
            failures++;
            continue;
        }

        if (line[0] != '/') {
            fprintf(stderr, "Entries must be absolute paths: %s\n", line);
            failures++;
            continue;
        }

        if (strcmp(line, "/") == 0 || strchr(line + 1, '/') == NULL) {
            fprintf(stderr, "Refusing to remove top-level path: %s\n", line);
            failures++;
            continue;
        } /* TODO : this would accept to nuke /usr/bin and others. */

        if (S_ISDIR(st.st_mode)) {
            if (remove_tree(line) == -1) {  /* TODO : make this a purge flag. */
                fprintf(stderr, "Failed to delete %s: %s\n", line, strerror(errno));
                failures++;
            } else printf("Removing %s\n", line);
        }else if (remove(line) == -1) {
            fprintf(stderr, "Failed to delete %s: %s\n", line, strerror(errno));
            failures++;
        } else printf("Removing %s\n", line);
    }

    if (ferror(fp)) { perror("fgets"); failures++; }
    fclose(fp);
    return failures ? -1 : 0;
}

int check_collisions_list(const char *list_path) {
    FILE *fp = fopen(list_path, "r");
    if (fp == NULL) { perror("fopen list"); return -1; }

    char line[PATH_MAX];
    int collisions = 0;

    while (fgets(line, sizeof line, fp) != NULL) {
        /* strip trailing newline / carriage return */
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[--len] = '\0';
        }
        if (len == 0) continue; /* skip blank lines */

        if (access(line, F_OK) == 0) {
            printf("%s already exists.\n", line);
            collisions++;
        }
    }

    if (ferror(fp)) { perror("fgets"); collisions++; }
    fclose(fp);
    return collisions ? -1 : 0;
}
