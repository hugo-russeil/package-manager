#!/bin/python3
# SPDX-License-Identifier: AGPL-3.0-or-later

import sys
import urllib.request

if len(sys.argv) != 3:
    sys.exit("usage: download.py <url> <dest>")

urllib.request.urlretrieve(sys.argv[1], sys.argv[2])
