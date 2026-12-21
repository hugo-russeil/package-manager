# package-manager

Build from source package manager built for LFS.

## Description

This is a build from source package manager designed for minimal systems, such as Linux From Scratch, which is my usecase. The objective is to be able to track and easily remove installed packages. It is however not intended to take away the "do it yourself" aspect of the LFS experience: the installation process works through "receipes", which are basically shell scripts, defining how to build the packages. It up to you to write these receipes, and thus define exactly how the packages should be built. This program is mostly intended to be helpful for managing already installed packages.

## Getting Started

### Dependencies

#### Optional dependencies

This program has an optional dependency on `libcurl`, which it uses to download the source tarball for your packages. As `curl` is not present by default on a minimal LFS install, the package manager can be built without it, in which case it will instead outsource the downloading tasks to `Python3`, which should be present on any LFS install.

#### Runtime dependencies

- `Python3`, to download packages in case `libcurl` is unavailable.
- `tar`, to be able to decompress source tarballs.
- Any shell, in order to interpret receipes. (It is then up to you to adapt your receipes to be compatible with your shell of choice.)

These dependencies should already be satisfied on a minimal LFS system.

### Compatibility

This program was tested on Devuan GNU/Linux 6 "excalibur", as well as Linux From Scratch 12.4. Other systems are untested, though it should theoretically work properly on most UNIX-like systems.

### Installing

No release is available yet; however, if you want to try this program out, you can clone this repositry, and run :

```
sh autogen.sh
./configure
make install
```

### Executing program

To run this program, invoke it from the terminal, passing in arguments, such as :
```
pkg install <path/to/receipe>
```
```
pkg remove <package>
```
```
pkg list
```

## License

This program is free software: you can redistribute it and/or modify it under the terms of the GNU Affero General Public License as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License along with this program.  If not, see <https://www.gnu.org/licenses/>.
