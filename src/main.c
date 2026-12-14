/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file main.c
 * @brief main entrypoint for the program.
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char** argv) {
    if (argc != 3) {
        fprintf(stderr, "usage: %s <url> <dest>\n", argv[0]);
        return 1;
    }

    char *args[] = {
        "python3", "download.py",
        argv[1],
        argv[2],
        NULL
    };

    pid_t pid = fork();
    if (pid == 0) {
        execvp("python3", args);
        perror("execvp");
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    } else {
        return 1;
    }

}
