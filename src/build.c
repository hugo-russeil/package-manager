/**
 * @file build.c
 * @brief Implements package building process.
 */

#include <stdio.h>
#include <unistd.h>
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

void build_pkg(char *path) {
    extract(path);
    chdir("build");
    if(check_build_target()) return;

}
