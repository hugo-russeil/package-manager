/**
 * SPDX-License-Identifier: AGPL-3.0-or-later
 * @file download.c
 * @brief Provides downloading functionality.
 */

#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#ifdef HAVE_LIBCURL
#include <curl/curl.h>
#endif

#include "download.h"

#ifdef HAVE_LIBCURL
static size_t write_data(void *ptr, size_t size, size_t nmemb, FILE *stream) {
    size_t written = fwrite(ptr, size, nmemb, stream);
    return written;
}
#endif

int download_from_url(char* url, char* target_path) {
    printf("Downloading from %s... ", url);
    fflush(stdout);

    #ifdef HAVE_LIBCURL

    CURL *curl;
    FILE *fp;
    CURLcode res;
    curl = curl_easy_init();
    if (!curl) return -1;

    fp = fopen(target_path, "wb");
    if (!fp) {
        curl_easy_cleanup(curl);
        return -1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 10L);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
    res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    fclose(fp);

    if (res != CURLE_OK) {
        remove(target_path);
        return -1;
    }

    #else

    char *args[] = {
        "python3", "-c",
        "import sys; import urllib.request;" 
        "urllib.request.urlretrieve(sys.argv[1], sys.argv[2])",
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
        return -1;
    }

    #endif

    printf("OK.\n");
    return 0;
}
