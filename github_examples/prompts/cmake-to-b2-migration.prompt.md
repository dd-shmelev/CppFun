---
name: cmake-to-b2-migration
agent: agent
description: 'Migrate a CMakeLists.txt in src/CE/rpgen to a Jamfile that follows the b2 toolchain conventions.'
---

You are migrating a CMakeLists.txt file to a Boost.Build Jamfile.

Before doing anything else, read the build toolchain instructions:
`.github/instructions/b2-build-toolchain.instructions.md`

Follow every rule in that file exactly. The checklist at the bottom of that file is your acceptance test — the generated Jamfile must pass every item before you present it.

---

## Context

The target file (identified by the user or the file open in the editor) is a `CMakeLists.txt` in `src/CE/rpgen/`. You must:

1. Read the CMakeLists.txt in full.
2. Read the corresponding Jamfile if one already exists (update rather than replace).
3. Read `src/CE/Jamfile` to find the correct `use-project` entry, or add one if missing.

---

## Migration Steps

### Step 1 — Identify the target type

Determine what the CMakeLists.txt builds:

| CMake construct | b2 equivalent |
|-----------------|---------------|
| `add_library(<name> STATIC ...)` | `lib <name> : $(SOURCES) : <link>static ... ;` |
| `add_library(<name> SHARED ...)` | `lib <name> : $(SOURCES) : <link>shared ... ;` |
| `add_executable(<name> ...)` | `exe <name> : <sources> : <libraries> ;` |
| `add_executable(<name> ...)` + GTest | `unit-test <name> : <sources> : <libraries> ;` |

### Step 2 — Extract and translate each CMake element

For every CMake element, apply the corresponding b2 translation:

| CMake | b2 |
|-------|----|
| `target_sources(... <files>)` / `SOURCES` variable | `local SOURCES = <files> ;`  — one file per line, alphabetically sorted |
| `target_include_directories(... <path>)` | `<include><path>` in project requirements or target requirements |
| `target_compile_definitions(... <DEF>)` | `<define><DEF>` in target requirements |
| `target_link_libraries(... <lib>)` | `<library>/<project>//<target>` — look up the rooted path in `src/CE/Jamfile` |
| `target_compile_options(... /flag)` | `<toolset>msvc:<cxxflags>/flag` |
| `target_compile_options(... -flag)` | `<toolset>gcc:<cxxflags>-flag` |
| `set_source_files_properties(<file> COMPILE_FLAGS ...)` | `<toolset>...:<source><file>/<cxxflags>...` per-source flag |
| `if(MSVC)` / `if(UNIX)` / `if(MINGW)` | `<toolset>msvc:` / `<target-os>linux:` / `<toolset>gcc,<target-os>windows:` |
| GTest `find_package` / link | `<library>/ProphetDev//gtest`, `<library>/Generic/SharedUtils/gtestUtilities//gtestUtilities` |
| Boost link | `<library>/ProphetDev//boost-libs` |
| `CMAKE_CURRENT_BINARY_DIR` generated files | reference pre-generated copies in `gen/` subdirectory |

### Step 3 — Write the Jamfile

Follow the Jamfile structure from the b2 instructions exactly:

```
# Jamfile : <path relative to src/> - <one-line description>
# ----------------------------------------------------------------
# Mirrors: src/<path>/CMakeLists.txt

project /<rooted-id>
    : requirements
        <include>.
        <include>...
    ;

local SOURCES =
    File1.cpp
    File2.cpp
    ;

<target-rule> <TargetName>
    : $(SOURCES)
    : <link>static|shared    (omit for exe/unit-test)
      <define>...
      <library>/CE/...//...
    : # default-build
    : # usage-requirements
      <include>.
    ;
```

Rules that must be followed:
- Use the **four-section `:` separator** on every target, with comment placeholders for empty sections.
- No wildcards in source lists.
- MinGW system libraries (`version`, `iphlpapi`, `ws2_32`) always guarded with `<toolset>gcc,<target-os>windows:`.
- Do **not** duplicate flags already set in `src/Jamroot` (e.g. `/MP`, `/DEBUG`, `warnings-as-errors`, `cxxstd`).
- Add a comment on any per-source flag explaining why it is needed.

### Step 4 — Update src/CE/Jamfile

If the sub-project is not yet registered, add a `use-project` line in the appropriate section of `src/CE/Jamfile`. Align it vertically with the surrounding block.

```jam
use-project /CE/<TargetName>   : rpgen/<subdirectory> ;
```

### Step 5 — Verify the checklist

Before presenting the result, confirm every item:

- [ ] Header comment with `# Mirrors: src/.../CMakeLists.txt`
- [ ] Rooted project ID matching `src/CE/Jamfile`
- [ ] All sources listed explicitly, one per line
- [ ] Four-section `:` convention on every target
- [ ] No flags duplicated from Jamroot
- [ ] MinGW system libs guarded correctly
- [ ] `use-project` entry added to `src/CE/Jamfile`
- [ ] In sync with CMakeLists.txt

---

## Output

Present:
1. The complete Jamfile contents.
2. The `use-project` line to add to `src/CE/Jamfile` (if new).
3. Any CMake constructs that could not be directly translated, with an explanation and a suggested workaround.
