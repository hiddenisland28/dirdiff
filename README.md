# dirdiff

`dirdiff` is a small, dependency-free C++ command-line tool for comparing two
directory trees recursively. It reports:

- files or directories that exist only on one side
- type mismatches, such as a path that is a file on one side and a directory on the other
- files whose contents differ

File contents are compared first by size and then by SHA-256 hash, so large
files are not read byte-by-byte unless their sizes match.

## Build

```sh
cmake -S . -B build
cmake --build build
```

## Usage

```sh
./build/dirdiff LEFT_DIRECTORY RIGHT_DIRECTORY
```

Example:

```sh
./build/dirdiff ./project-a ./project-b
```

Possible output:

```text
Only in ./project-a: notes/todo.txt
Only in ./project-b: assets/logo.png
Files differ: src/config.json (184 bytes vs 201 bytes)
Type mismatch: data/cache (left: directory, right: file)
```

Use `--hashes` to include SHA-256 digests for files with identical sizes but
different contents:

```sh
./build/dirdiff --hashes ./project-a ./project-b
```

Use `--summary` to print the total number of differences found:

```sh
./build/dirdiff --summary ./project-a ./project-b
```

Exit status:

- `0`: the directory trees are equivalent
- `1`: differences were found
- `2`: usage or filesystem error

## Tests

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```
