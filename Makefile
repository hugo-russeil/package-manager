# =============================================================
#                           Makefile
# =============================================================

# ---- Compiler ----
CC = gcc

# ---- Language standard ----
CSTD = c11

# ---- Directories ----
SRC_DIR     = src
INCLUDE_DIR = include

# ---- Include paths ----
INCLUDES = \
  -I $(INCLUDE_DIR) \
  -I /usr/local/include

# ---- Sources ----
SRC = $(wildcard $(SRC_DIR)/*.c)

# ---- Build output ----
BUILD = pkg.elf

# ---- Strict flags ----
WARNING_FLAGS = \
  -pedantic-errors \
  -Wall -Wextra -Werror \
  -Wformat=2 -Wformat-security -Wformat-truncation -Wformat-overflow \
  -Wundef \
  -Wshadow \
  -Wcast-align -Wcast-qual -Wwrite-strings \
  -Wpointer-arith \
  -Wstrict-prototypes -Wmissing-prototypes -Wold-style-definition \
  -Wmissing-declarations -Wredundant-decls \
  -Wswitch-enum -Wswitch-default \
  -Wvla \
  -Wnull-dereference \
  -Wdouble-promotion \
  -Wno-unused-parameter \
  -Wimplicit-fallthrough \
  -Wlogical-op \
  -Wduplicated-cond \
  -Wduplicated-branches \
  -Wshift-overflow=2 \
  -Wshift-negative-value \
  -Wstringop-truncation \
  -Walloc-zero \
  -Wfloat-equal \
  -Wjump-misses-init \
  -Wtrampolines

# ---- Debug flags ----
DEBUG_FLAGS = \
  -ggdb3 -O0 \
  -fno-omit-frame-pointer \
  -fvar-tracking-assignments \
  -fno-eliminate-unused-debug-types \
  -frecord-gcc-switches \
  -fsanitize=address,undefined,signed-integer-overflow,bounds \
  -fno-sanitize-recover=all \
  -fsanitize-address-use-after-scope

# ---- Compile flags ----
CFLAGS = $(INCLUDES) -std=$(CSTD)

# ============================================================
# Targets
# ============================================================

all: $(BUILD)

strict : CFLAGS += $(WARNING_FLAGS)
strict : $(BUILD)

debug: CFLAGS += $(DEBUG_FLAGS)
debug: $(BUILD)

$(BUILD): $(SRC)
	$(CC) $(CFLAGS)  $^ -o $@

# =============================================================
# Cleanup
# =============================================================

clean:
	rm -rf $(BUILD)

.PHONY: all strict debug clean
