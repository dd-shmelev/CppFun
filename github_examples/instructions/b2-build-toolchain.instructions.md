---
applyTo: "src/**/Jamfile,src/**/Jamroot,src/**/*.jam"
description: "b2 (Boost.Build) and cl.exe toolchain conventions for ProphetDev. Apply when writing or reviewing Jamfiles, Jamroot, or b2 build configuration."
---

# b2 (Boost.Build) Toolchain Standards

This document defines conventions for writing and maintaining Jamfiles and Jamroot in this project, which uses **Boost.Build (b2) 1.82.0** as the build system for the CE subsystem.

---

## Context: CMake ↔ b2 Coexistence

- **CMake** is the current active build pipeline (invoked via PowerShell scripts).
- **b2 / Boost.Build** is the target build system being migrated to. Jamfiles now exist in `src/CE/rpgen/**` and `src/CE/`.
- **Every Jamfile mirrors its corresponding `CMakeLists.txt`** — they must be kept in sync when sources, includes, defines, or dependencies change in either.
- b2 is invoked from the **`src/` directory** (where `Jamroot` lives). Never invoke b2 from a subdirectory unless targeting a specific project.

---

## Jamfile Header Comment

Every Jamfile must begin with a header comment that names its project and the CMakeLists.txt it mirrors:

```jam
# Jamfile : src/CE/rpgen/prodanalyser - ProdAnalyserLib static library
# ----------------------------------------------------------------
# Mirrors: src/CE/rpgen/prodanalyser/CMakeLists.txt
```

---

## Project Declaration

Every Jamfile declares its project using a **rooted ID** matching the `use-project` entry in the parent aggregator Jamfile (`src/CE/Jamfile` or `src/Jamroot`):

```jam
# ✅ GOOD - rooted project ID matching the use-project entry in the parent
project /CE/ProdAnalyserLib
    : requirements
        <include>.
        <include>include
        <include>gen
        <include>$(BOOST_EXT_ROOT)/include
    ;
```

- Project IDs use **PascalCase** matching the CMake target name: `/CE/ProdAnalyserLib`, `/CE/CodeGenDll`, `/CE/gtest_Fingerprints`.
- `requirements` holds includes and defines that apply to **all sources** in this Jamfile.
- Use `path-constant` variables from `Jamroot` (e.g., `$(BOOST_EXT_ROOT)`, `$(GTEST_ROOT)`) rather than hardcoded paths.

---

## Local Path Variables

Declare local path shortcuts near the top of the Jamfile, before the source list:

```jam
# ✅ GOOD
local ce-shared = ../../shared ;
local ce-pub    = ../../Public/CE ;
local rpgen     = .. ;
```

Use **kebab-case** for local Jam variables: `ce-shared`, `boost-search-linux`.

---

## Source Lists

Collect sources into a local `SOURCES` variable — one file per line, alphabetically sorted within logical groups:

```jam
# ✅ GOOD
local SOURCES =
    AbstractVarIncGen.cpp
    AccumulationFunctor.cpp
    AddNestedSimAliasFunctor.cpp
    # ...
    WhileLoop.cpp
    WorkspaceFunctor.cpp
    ;
```

- One source file per line.
- No trailing spaces; the `;` at the end of the list is on its own line.
- Sources from other directories use the local variable prefix: `$(rpgen)/prodanalyser/DataTypes.cpp`.
- **Never use wildcards** (`*.cpp`). All sources must be listed explicitly, mirroring the explicit list in CMakeLists.txt.

---

## Target Declarations

### Static Library (`lib` — static)

```jam
lib ProdAnalyserLib
    : $(SOURCES)
    : <link>static
      <define>_LIB
      <define>PRODANALYSER_EXPORTS
      <target-os>linux:<cxxflags>-fPIC
      <toolset>msvc:<cxxflags>"/std:c++17"
    : # default-build
    : # usage-requirements
      <include>.
      <include>include
      <include>$(BOOST_EXT_ROOT)/include
    ;
```

### Shared Library / DLL (`lib` — shared)

```jam
lib CodeGenDll
    : $(SOURCES)
    : <link>shared
      <define>CODEGENDLL_EXPORTS
      <target-os>linux:<cxxflags>-fPIC
      <target-os>linux:<cxxflags>-fno-gnu-unique
      <library>/CE/RunDefinitionXML//RunDefinitionXML
    : # default-build
    : # usage-requirements
      <include>.
      <include>../codegen
    ;
```

### Executable (`exe`)

```jam
exe CodeGen
    : CgCmdLine.cpp
      codegen.cpp
    : <library>/CE/CodeGenDll//CodeGenDll
      <library>/CE/CESharedLib//CESharedLib
      <library>/ProphetDev//boost-libs
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//version
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//iphlpapi
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//ws2_32
    ;
```

### Unit Test (`unit-test`)

```jam
unit-test gtest_ProdAnalyserClasses
    : SomeTest.cpp
      AnotherTest.cpp
    : <library>/CE/ProdAnalyserLib//ProdAnalyserLib
      <library>/Generic/SharedUtils/gtestUtilities//gtestUtilities
      <library>/ProphetDev//gtest
      <library>/ProphetDev//boost-libs
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//version
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//iphlpapi
      <toolset>gcc,<target-os>windows:<library>/ProphetDev//ws2_32
    ;
```

### The Four-Section Rule

Every target declaration uses exactly **four `:` separators**:

```
target-rule target-name
    : sources
    : requirements (build-time)
    : default-build
    : usage-requirements (propagated to dependents)
    ;
```

If a section is empty, write `# default-build` or `# usage-requirements` as a comment placeholder so the intent is clear.

---

## Library Dependencies

Reference libraries by their **rooted project path + target name**:

```jam
# ✅ GOOD - project library
<library>/CE/CodeGenDll//CodeGenDll

# ✅ GOOD - Jamroot-declared third-party alias
<library>/ProphetDev//boost-libs
<library>/ProphetDev//gtest

# ✅ GOOD - runtime-only dependency (no link, just ordering)
<dependency>/CE/CodeGen//CodeGen
```

- **`<library>`** = link-time dependency (headers + link).
- **`<dependency>`** = build-order / runtime dependency only (no linking).
- MinGW Windows system libraries (`version`, `iphlpapi`, `ws2_32`) are always guarded with `<toolset>gcc,<target-os>windows:`.

---

## Platform-Conditional Requirements

Use feature conditions inline on requirement lines:

```jam
# ✅ GOOD - target-os condition
<target-os>linux:<cxxflags>-fPIC
<target-os>windows:<define>_WINDOWS

# ✅ GOOD - toolset condition
<toolset>msvc:<cxxflags>/MP
<toolset>gcc:<cxxflags>-fvisibility=hidden

# ✅ GOOD - compound condition (toolset AND target-os)
<toolset>gcc,<target-os>windows:<library>/ProphetDev//version

# ✅ GOOD - variant condition
<variant>debug:<define>_DEBUG
<variant>debug,<toolset>msvc:<cxxflags>/Zi
```

For source-file selection that depends on the OS, use the `os.on-unix` Jam function at the top of the Jamfile (not inside the target declaration):

```jam
import os ;

if [ os.on-unix ]
{
    SOURCES += unix/PlatformSpecific.cpp ;
}
else
{
    SOURCES += win32/PlatformSpecific.cpp ;
}
```

---

## Per-Source Compiler Flags

Apply special flags to individual sources using `<toolset>:<source>file/<cxxflags>` inside the requirements section:

```jam
# ✅ GOOD - bigobj for a large translation unit in debug MSVC builds
<variant>debug,<toolset>msvc:<source>CodeGenManager.cpp/<cxxflags>/bigobj

# ✅ GOOD - suppress warnings in generated parser files
<toolset>msvc:<source>gen/gram.cpp/<cxxflags>/wd4244
<toolset>gcc:<source>gen/Scan.cpp/<cxxflags>"-Wno-write-strings -Wno-unused-parameter"
```

Use per-source flags sparingly — prefer fixing the root cause. Always add a comment explaining why the flag is needed.

---

## MSVC (cl.exe) Flags Reference

These are the project-wide MSVC flags set in `Jamroot`. **Do not duplicate them** in child Jamfiles:

| Flag | b2 property | Purpose |
|------|-------------|---------|
| `/MP` | `<toolset>msvc:<cxxflags>/MP` | Parallel compilation (multi-processor) |
| `/DEBUG` | `<toolset>msvc:<linkflags>/DEBUG` | Include debug symbols in release PDBs |
| `/Zi` | `<variant>debug,<toolset>msvc:<cxxflags>/Zi` | Full debug info in debug builds |
| warnings-as-errors | `<toolset>msvc:<warnings-as-errors>on` | Treat all warnings as errors |
| `/std:c++17` | `<toolset>msvc:<cxxflags>"/std:c++17"` | C++17 standard (explicit on ProdAnalyserLib) |

Child Jamfiles **may** add:
- `/bigobj` on specific large `.cpp` files (per-source, debug only).
- `/wd<nnnn>` to suppress specific warnings in legacy or generated files (per-source, with comment).

---

## Generated Files (Bison / Flex)

The grammar parser (`gram.cpp`, `Scan.cpp`) is generated by bison/flex. In b2 builds:

- Reference the **pre-generated copies** in `gen/` subdirectory: `gen/gram.cpp`, `gen/Scan.cpp`.
- Do **not** add a `make` rule to regenerate them during the b2 build unless a dedicated task explicitly requires it.
- The `gen/` directory must be on the include path: `<include>gen`.

```jam
# ✅ GOOD - reference pre-generated files directly
local SOURCES =
    gen/gram.cpp
    gen/Scan.cpp
    OtherSource.cpp
    ;
```

---

## Aggregator Jamfiles

### `rpgen/Jamfile` — alias aggregator

The rpgen Jamfile aggregates sub-targets into an `all` alias. Use comments to document why any sub-target is commented out:

```jam
project /CE/rpgen ;

alias all
    : /CE/ProdAnalyserLib//ProdAnalyserLib
#      /CE/CodeGen//CodeGen
#      /CE/CodeGenDll//CodeGenDll
      /CE/gtest_ProdAnalyserClasses//gtest_ProdAnalyserClasses
    ;
```

### `CE/Jamfile` — `use-project` registry

When adding a new sub-project, **always** add a `use-project` entry to `src/CE/Jamfile`:

```jam
# ✅ GOOD - register new sub-project
use-project /CE/MyNewLib : rpgen/mynewlib ;
```

The entry must align vertically with the surrounding block. Group related entries together with a comment.

---

## b2 Command-Line Reference

All commands are run from the **`src/` directory**.

```bat
# Build everything (default: release, x64, multi-threading)
b2

# Build a specific target
b2 /CE/CodeGen//CodeGen

# Build with debug variant
b2 variant=debug /CE/ProdAnalyserLib//ProdAnalyserLib

# Specify toolset explicitly
b2 toolset=msvc variant=release

# Parallel build (n jobs = n cores by default)
b2

# Parallel build (N jobs, where N is the number of cores)
b2 -j32

# Rebuild all (ignore timestamps)
b2 -a

# Clean targets in current project tree
b2 --clean

# Clean all targets project-wide
b2 --clean-all

# Dry run (print commands without executing)
b2 -n

# Stop at first error
b2 -q

# Suppress informational output
b2 -d0

# Custom build output directory
b2 --build-dir=../my_build_dir
```

Default build properties (from `Jamroot`):
- `variant=release`
- `address-model=64`
- `threading=multi`
- `cxxstd=17`

---

## Summary Checklist

### Every Jamfile Change Should:
- [ ] Have a header comment with project name and `Mirrors: src/.../CMakeLists.txt`
- [ ] Use a rooted project ID matching the `use-project` entry in the parent
- [ ] List sources explicitly (no wildcards), one per line
- [ ] Use the four-section `:` convention for every target
- [ ] Not duplicate project-wide flags already set in `Jamroot`
- [ ] Guard MinGW system libs behind `<toolset>gcc,<target-os>windows:`
- [ ] Add a `use-project` entry in `src/CE/Jamfile` for any new sub-project
- [ ] Keep in sync with the corresponding `CMakeLists.txt`
- [ ] Explain per-source flag overrides with a comment
