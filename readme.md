# Unix Text Utilities (`cat` & `grep`)

A C11 implementation of the standard Unix command-line text utilities `cat` and `grep`, supporting POSIX/GNU flags, regular expression matching, dynamic pattern storage, and automated integration testing against native Bash utilities.

## Tech Stack
* **Language:** C (C11, compiled with `-Wall -Wextra -Werror`)
* **Libraries:** POSIX Regular Expressions (`<regex.h>`), `getopt_long` (`<getopt.h>`)
* **Build & QA:** GNU Make, Bash integration test suites (`diff`), `cppcheck`, `clang-format`

## Key Engineering Highlights
* **`cat` Utility (`src/cat`):** Implemented single-pass character stream processing supporting short (`-b`, `-e`, `-n`, `-s`, `-t`, `-v`) and GNU long options (`--number-nonblank`, `--number`, `--squeeze-blank`, `--show-ends`, `--show-tabs`), non-printing ASCII/Meta character visualization, and blank-line squeezing.
* **`grep` Utility (`src/grep`):** Built a CLI parser (`getopt_long`) and regex matching engine (`regcomp`/`regexec`) supporting flags (`-e`, `-i`, `-v`, `-c`, `-l`, `-n`, `-h`, `-s`, `-f`, `-o`), paired flag combinations, priority overrides, and multi-pattern file loading (`-f`).
* **Dynamic Memory & Resource Management:** Implemented a resizable dynamic pattern array (`realloc`/`calloc`) with deterministic cleanup routines and safe file-descriptor handling across multi-file inputs.
* **Automated Integration Testing:** Verified output parity against system `cat` and `grep` binaries across single, paired, and multi-flag combinations using Bash `diff` test suites alongside `cppcheck` static analysis.

## Quick Start

### Prerequisites
* GCC compiler and GNU Make
* Bash (for running integration tests)

### Build & Run
```bash
# Build and test cat
cd src/cat
make
make test

# Build and test grep
cd ../grep
make
make test
```