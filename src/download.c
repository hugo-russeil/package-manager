/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file download.c
 * @brief Provides downloading functionality.
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

#include "download.h"

int download_from_url(char* url, char* target_path) {
    char *args[] = {
        "python3", "-c",
        "import sys; import urllib.request; urllib.request.urlretrieve(sys.argv[1], sys.argv[2])",
        url,
        target_path,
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
