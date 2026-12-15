# BIG_INT_CPP

BIG_INT_CPP is a C++11 implementation of a signed arbitrary-precision integer type, `BigInt`. Values are stored as decimal digits, so arithmetic is not limited to the range of built-in integer types. The project includes a command-line demo and GoogleTest-based tests.

## What it supports

- Constructing values from `long long` or decimal strings.
- Signed addition, subtraction, multiplication, integer division, and remainder.
- Comparisons: `==`, `!=`, `<`, `>`, `<=`, and `>=`.
- Compound assignments: `+=`, `-=`, `*=`, `/=`, and `%=`.
- Unary plus/minus and prefix/postfix increment and decrement.
- Stream input and output with `>>` and `<<`.

Division and remainder by zero throw `std::runtime_error`. Invalid stream input sets the stream's failure state and leaves the existing `BigInt` value unchanged. Integer division truncates toward zero; for example, `BigInt("-15") / BigInt("4")` is `-3`, and the remainder is `-3`.

## Try the `BigInt` type

The public header is `include/BigInt.hpp`. For example:

```cpp
#include "BigInt.hpp"
#include <iostream>

int main()
{
    const BigInt first("123456789012345678901234567890");
    const BigInt second("-98765432109876543210");

    std::cout << "sum:        " << first + second << '\n'
              << "difference: " << first - second << '\n'
              << "product:    " << first * second << '\n';
}
```

The repository's `BIG_INT` executable is an interactive demo. It asks for two signed whole numbers and shows the supported arithmetic, comparisons, assignment, unary, increment/decrement, and stream operators. Division and remainder are skipped when the second value is zero.

## Project layout

| Path | Purpose |
| --- | --- |
| `include/BigInt.hpp` | Public `BigInt` declaration and operator interface. |
| `src/` | Implementations of constructors, arithmetic, comparisons, assignment, I/O, and unary operators. |
| `main.cpp` | Interactive demo program (`BIG_INT`). |
| `tests/` | GoogleTest cases and their independent `CMakeLists.txt`. |
| `benchmark/bigint/` | Benchmarks for `BigInt` operations. |
| `benchmark/comparison/` | Benchmarks comparing `BigInt` with Boost.Multiprecision. |
| `benchmark/CMakeLists.txt` | Shared benchmark dependencies and build definition; can also be configured directly. |
| `CMakeLists.txt` | Defines the library and demo, with options for tests and benchmarks. |
| `CMakePresets.json` | Compiler/build presets; each preset enables vcpkg manifest mode. |
| `vcpkg.json` | Declares the project's test and benchmark dependencies for vcpkg. |

## Requirements

Choose one compiler toolchain; you do not need to install every toolchain listed here.

- Windows 10 or later, 64-bit.
- CMake 3.25 or newer to use the supplied presets.
- vcpkg installed at `%USERPROFILE%\vcpkg` (the path expected by `CMakePresets.json`).
- One supported C++ compiler and its build tools:
  - Visual Studio with the **Desktop development with C++** workload (MSVC).
  - Visual Studio with the ClangCL toolset.
  - MSYS2 UCRT64 with GCC and Ninja, or GCC and MinGW Make.
- Git to clone the repository. Alternatively, download and extract the source ZIP.

The tests use GoogleTest and Boost.Multiprecision; benchmarks use Google Benchmark and Boost.Multiprecision for the comparison target. You do not need to install these globally: the vcpkg manifest installs them into the selected build directory during CMake configuration.

### Install vcpkg (one time)

If vcpkg is not already installed at `%USERPROFILE%\vcpkg`, clone and bootstrap it from PowerShell:

```powershell
git clone https://github.com/microsoft/vcpkg.git "$env:USERPROFILE\vcpkg"
& "$env:USERPROFILE\vcpkg\bootstrap-vcpkg.bat"
```

The supplied presets use this location. If your vcpkg checkout is elsewhere, update the `toolchainFile` in `CMakePresets.json` to point to its `scripts\buildsystems\vcpkg.cmake`.

## Get the source

```powershell
git clone https://github.com/Kunsh2301/BIG_INT_CPP.git
cd BIG_INT_CPP
```

Run the CMake commands below from the repository root, the folder containing `CMakeLists.txt`. To see the preset names available in your checkout:

```powershell
cmake --list-presets
cmake --list-presets=build
```

## Build with vcpkg manifest mode

The presets enable manifest mode, use `vcpkg.json` in the repository as the manifest, and install packages under `out\build\<preset>-manifest\vcpkg_installed`. On the first configure, vcpkg resolves and installs GoogleTest automatically. You do not need to run `vcpkg install` yourself or pass `CMAKE_TOOLCHAIN_FILE` on the command line.

Keep the compiler's environment active while configuring and building:

- **MSVC or ClangCL:** open **Developer PowerShell for Visual Studio**.
- **MSYS2 UCRT64 MinGW:** use the **MSYS2 UCRT64** terminal, with CMake and the compiler/build tools available.
- **Ninja with MSVC or ClangCL:** use Developer PowerShell so the Visual Studio compiler environment is set.

### MSVC with Visual Studio

In Developer PowerShell, from the repository root:

```powershell
# Configure a 64-bit build; manifest dependencies are resolved here.
cmake --preset msvc-x64

# Build Debug.
cmake --build --preset msvc-x64

# Run the tests.
ctest --test-dir out\build\msvc-x64-manifest -C Debug --output-on-failure

# Run the interactive demo.
.\out\build\msvc-x64-manifest\Debug\BIG_INT.exe
```

For Release, keep the same configure tree and select the Release build preset:

```powershell
cmake --build --preset msvc-x64-release
ctest --test-dir out\build\msvc-x64-manifest -C Release --output-on-failure
.\out\build\msvc-x64-manifest\Release\BIG_INT.exe
```

The Visual Studio ClangCL presets work the same way: use `clang-cl-x64` for Debug and `clang-cl-x64-release` for Release. Run them from Developer PowerShell.

### MSYS2 UCRT64 MinGW with MinGW Makefiles

In the **MSYS2 UCRT64** terminal, from the repository root:

```bash
# Debug
cmake --preset mingw-ucrt64-gcc-16
cmake --build --preset mingw-ucrt64-gcc-16
ctest --test-dir out/build/mingw-ucrt64-gcc-16-manifest --output-on-failure
./out/build/mingw-ucrt64-gcc-16-manifest/BIG_INT.exe
```

For Release, configure into its separate build directory:

```bash
cmake --preset mingw-ucrt64-gcc-16-release
cmake --build --preset mingw-ucrt64-gcc-16-release
ctest --test-dir out/build/mingw-ucrt64-gcc-16-release-manifest --output-on-failure
./out/build/mingw-ucrt64-gcc-16-release-manifest/BIG_INT.exe
```

### Ninja presets

The Ninja presets use separate Debug and Release build directories. Use Developer PowerShell for Ninja MSVC/ClangCL, and a terminal where the selected MinGW compiler and Ninja are available for Ninja MinGW.

| Toolchain | Debug preset | Release preset |
| --- | --- | --- |
| Ninja with MSVC | `ninja-msvc-x64` | `ninja-msvc-x64-release` |
| Ninja with ClangCL | `ninja-clang-cl-x64` | `ninja-clang-cl-x64-release` |
| Ninja with MSYS2 UCRT64 GCC | `ninja-mingw-ucrt64-gcc-16` | `ninja-mingw-ucrt64-gcc-16-release` |

For the configuration you choose, configure, build, and test using the same preset name:

```powershell
cmake --preset ninja-clang-cl-x64
cmake --build --preset ninja-clang-cl-x64
ctest --test-dir out\build\ninja-clang-cl-x64-manifest --output-on-failure
.\out\build\ninja-clang-cl-x64-manifest\BIG_INT.exe
```

Replace `ninja-clang-cl-x64` with one of the other preset names in the table. For a Release preset, use its `-release` name; its output directory also ends in `-release-manifest`.

## Build tests and benchmarks

Tests and benchmarks are enabled by default. Configure the root project with the options you need:

```powershell
cmake -S . -B build -DBIG_INT_BUILD_TESTS=ON -DBIG_INT_BUILD_BENCHMARKS=ON
cmake --build build --config Release
```

Set either option to `OFF` to skip that component. Benchmark targets are split by purpose:

- `BIG_INT_BENCHMARKS` runs benchmarks for the `BigInt` implementation.
- `BIG_INT_COMPARISON_BENCHMARKS` compares `BigInt` arithmetic with Boost.Multiprecision.

The benchmark project can also be configured separately from its folder. With vcpkg installed at the documented default location:

```powershell
cmake -S benchmark -B build-bench `
  -DCMAKE_TOOLCHAIN_FILE="$env:USERPROFILE/vcpkg/scripts/buildsystems/vcpkg.cmake" `
  -DVCPKG_MANIFEST_MODE=ON `
  -DVCPKG_MANIFEST_DIR="$PWD"
cmake --build build-bench --config Release
```

This standalone configuration builds the library needed by the benchmarks without building the demo or tests.

If an existing build directory was previously configured with benchmarks disabled, reconfigure it with `cmake --fresh --preset mingw-ucrt64-gcc-16-release` so the default ON setting is applied.

## Run benchmarks

The benchmark executables accept Google Benchmark filters and options. Run the
full `BigInt` benchmark suite from a Visual Studio Release build with:

```powershell
.\out\build\msvc-x64-manifest\benchmark\bigint\Release\BIG_INT_BENCHMARKS.exe
```

To compare `BigInt` with Boost.Multiprecision:

```powershell
.\out\build\msvc-x64-manifest\benchmark\comparison\Release\BIG_INT_COMPARISON_BENCHMARKS.exe
```

For Ninja builds, the executables are in the selected build directory:

```powershell
.\out\build\ninja-clang-cl-x64-manifest\BIG_INT_BENCHMARKS.exe
.\out\build\ninja-clang-cl-x64-manifest\BIG_INT_COMPARISON_BENCHMARKS.exe
```

Use `--benchmark_filter=<pattern>` to run a subset and `--benchmark_list_tests`
to list the registered benchmarks. Results report elapsed time and the
digit/payload counters recorded by each benchmark.

## Run and select tests

CTest registers the `BIG_INT_TESTS` executable, which runs the GoogleTest cases for constructors, arithmetic, comparisons, compound assignments, I/O, and unary operators.

Run all tests after building:

```powershell
ctest --test-dir out\build\msvc-x64-manifest -C Debug --output-on-failure
```

To list the individual GoogleTest cases or run a subset, invoke the test executable directly. For a Visual Studio Debug build:

```powershell
.\out\build\msvc-x64-manifest\Debug\BIG_INT_TESTS.exe --gtest_list_tests
.\out\build\msvc-x64-manifest\Debug\BIG_INT_TESTS.exe --gtest_filter=BigIntArithmetic.*
```

For a Ninja build, the executable is directly inside the build directory (there is no `Debug` subdirectory):

```powershell
.\out\build\ninja-clang-cl-x64-manifest\BIG_INT_TESTS.exe --gtest_list_tests
```

## Troubleshooting

- **CMake cannot find vcpkg:** check that `%USERPROFILE%\vcpkg\scripts\buildsystems\vcpkg.cmake` exists, or update the `toolchainFile` path in `CMakePresets.json`.
- **CMake cannot find the compiler:** open the matching Developer PowerShell or MSYS2 UCRT64 terminal, and check that the compiler is available there.
- **A preset configure fails after changing compilers:** configure each compiler with its own preset/build directory; do not reuse a build directory configured for another compiler.
- **A test fails:** rerun CTest with `--output-on-failure`, or run `BIG_INT_TESTS.exe` directly to see GoogleTest's case-level output.

Generated build directories, installed dependencies, and binaries are local build outputs; they are not source files to commit.
