#!/bin/sh
# SPDX-License-Identifier: AGPL-3.0-or-later

# This script downloads a file from a specified 
# URL, and saves it to a specified file on disk.
# As a fresh LFS install comes with neither
# curl nor wget, it relies on Python's urllib.

if [ "$#" -eq 2 ]; then
    cmd="import urllib.request; urllib.request.urlretrieve(\"$1\", \"$2\")"
    python3 -c "$cmd"
else
    echo "Usage: downloader.sh [source url] [target file]"
fi
