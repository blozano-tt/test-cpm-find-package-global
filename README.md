# test-cpm-find-package-global

Minimal reproduction proving that **CPM.cmake already supports `GLOBAL` visibility** for `find_package` imported targets — via `FIND_PACKAGE_ARGUMENTS "GLOBAL"`.

This was created in response to [tenstorrent/tt-umd#2187](https://github.com/tenstorrent/tt-umd/pull/2187), where the claim is made that _"CPMAddPackage doesn't support GLOBAL"_. That claim is **incorrect**.

## Project Structure

```
.
├── CMakeLists.txt          # Root — adds three subdirectories
├── third_party/            # CPMAddPackage calls (analogous to tt-umd third_party/)
│   └── CMakeLists.txt
├── lib_a/                  # Sibling library that links fmt::fmt
│   ├── CMakeLists.txt
│   ├── lib_a.h
│   └── lib_a.cpp
└── app/                    # Executable that links lib_a
    ├── CMakeLists.txt
    └── main.cpp
```

The key insight: `third_party/` calls `CPMAddPackage` for **fmt**. Sibling directory `lib_a/` depends on `fmt::fmt`. Without `GLOBAL`, the IMPORTED target created by `find_package` inside `third_party/` is **invisible** in `lib_a/`.

## How to Test

### Prerequisites

- CMake ≥ 3.25
- A C++17 compiler
- For the local-packages tests: `libfmt-dev` (Ubuntu/Debian) or equivalent

### Test 1 — Normal CPM download (baseline, always works)

```bash
cmake -B build
cmake --build build
./build/app/demo
```

CPM downloads fmt from GitHub, builds it via `add_subdirectory`. Targets are regular (non-IMPORTED) and globally visible by default.

### Test 2 — `CPM_USE_LOCAL_PACKAGES=ON` with `FIND_PACKAGE_ARGUMENTS "GLOBAL"`

```bash
sudo apt-get install -y libfmt-dev   # install system fmt
cmake -B build -DCPM_USE_LOCAL_PACKAGES=ON
cmake --build build
./build/app/demo
```

CPM calls `find_package(fmt ... GLOBAL QUIET)`, finds the system package, and the `GLOBAL` keyword promotes the IMPORTED targets to global scope. `lib_a/` can see `fmt::fmt` even though `find_package` was called in `third_party/`.

Look for this in the configure output:
```
[third_party] fmt::fmt  TYPE=SHARED_LIBRARY  IMPORTED=TRUE  IMPORTED_GLOBAL=TRUE
```

### Test 3 — `CMAKE_FIND_PACKAGE_TARGETS_GLOBAL=ON` (zero code changes alternative)

```bash
cmake -B build -DCPM_USE_LOCAL_PACKAGES=ON \
               -DCMAKE_FIND_PACKAGE_TARGETS_GLOBAL=ON
cmake --build build
```

This CMake variable (available since 3.24) makes **all** `find_package` calls promote their targets to global scope. **No source code changes needed at all** — just pass the flag.

### Control — Prove it fails WITHOUT GLOBAL

Edit `third_party/CMakeLists.txt` and **remove** `FIND_PACKAGE_ARGUMENTS "GLOBAL"` from the `CPMAddPackage` call, then:

```bash
cmake -B build_no_global -DCPM_USE_LOCAL_PACKAGES=ON
```

You will see:
```
[third_party] fmt::fmt  TYPE=SHARED_LIBRARY  IMPORTED=TRUE  IMPORTED_GLOBAL=FALSE
```
followed by a configure error because `lib_a/` cannot find `fmt::fmt`.

## Relevance to tt-umd#2187

The PR makes ~100 lines of invasive changes (removing target_link_libraries, switching to pkg-config for hwloc, adding manual include-dir plumbing, etc.) based on the premise that CPM can't do `GLOBAL`. In reality, the Nix use case can be fully supported with **zero code changes to tt-umd** by passing:

```bash
cmake ... -DCPM_USE_LOCAL_PACKAGES=ON \
          -DCMAKE_FIND_PACKAGE_TARGETS_GLOBAL=ON
```

Or, if the project wants to be explicit, by simply adding `FIND_PACKAGE_ARGUMENTS "GLOBAL"` to the relevant `CPMAddPackage` calls in `third_party/CMakeLists.txt`.
