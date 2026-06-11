---
name: prodanalyser-refactor2
description: 'Refactor ProdAnalyser/CodeGen C++ to modern C++17: smart pointers, algorithms, RAII, const correctness'
agent: agent
---
# Refactor to Modern C++

Refactor ProdAnalyser and CodeGen C++ code to follow modern C++17 best practices and coding standards.

## Instructions

Use the **ProdAnalyser-Developer** agent with **cpp-development**, **cpp-design-patterns**, **cpp-refactoring-and-modernisation**, **cpp-software-design** skills to refactor code while maintaining compatibility.

### Input Required
- **File or Directory**: ${{TARGET_PATH}} (e.g., "src/CE/rpgen/prodanalyser/DeclarationManager.cpp")
- **Refactoring Focus**: ${{FOCUS}} (e.g., "smart pointers", "algorithms", "range-based for", "const correctness", "exception safety")

### What This Prompt Does

1. **Analyses existing code** for C++17 compliance
2. **Identifies modernisation opportunities**:
   - Replace raw pointers with smart pointers
   - Use auto appropriately
   - Consider std algorithms over manual loops
   - Apply range-based for loops
   - Add const correctness
   - Check for exception safety and use RAII
   - Use `override` and `final` for virtual methods
   - Use uniform initialisation
   - Apply structured bindings
3. **Refactors code** following [prodanalyser-cpp-standards.instructions.md](../instructions/prodanalyser-cpp-standards.instructions.md)
4. **Validates changes** with build and tests
5. **Ensures backward compatibility**

### Commands

```bat
REM All commands run from <repo-root>\src

REM Build prodanalyser before refactoring (baseline)
b2 -j $([System.Environment]::ProcessorCount) -d0 -q --toolset=msvc --build-type=complete architecture=x86 address-model=64 CE/rpgen/prodanalyser

REM Search for specific patterns to refactor
Select-String -Recurse -Path src/CE/rpgen/prodanalyser -Pattern " new "  # Find raw pointers
Select-String -Recurse -Path src/CE/rpgen/prodanalyser -Pattern "for \(int i"  # Find index-based loops

REM Rebuild after changes
b2 -j $([System.Environment]::ProcessorCount) -a -d0 -q --toolset=msvc --build-type=complete architecture=x86 address-model=64 CE/rpgen/prodanalyser
```

### Prerequisites

- Read [prodanalyser-cpp-standards.instructions.md](../instructions/prodanalyser-cpp-standards.instructions.md)
- Unit tests pass

### Example Usage

Refactor prodanalyser/DeclarationManager.cpp:
```
@ProdAnalyser-Developer Refactor src/CE/rpgen/prodanalyser/DeclarationManager.cpp to use smart pointers instead of raw pointers
```

Modernize entire module:
```
@ProdAnalyser-Developer Refactor all of prodanalyser to modern C++17 - focus on const correctness and auto usage
```

Apply specific pattern:
```
@ProdAnalyser-Developer Convert index-based for loops to range-based for loops where possible in prodanalyser/DeclarationManager.cpp
```

### Refactoring Checklist

Before refactoring:
- [ ] Code builds successfully
- [ ] All tests pass
- [ ] Understand code functionality

Refactoring targets:
- [ ] Replace raw pointers with `std::unique_ptr` or `std::shared_ptr`
- [ ] Use `auto` for verbose type declarations
- [ ] Convert to range-based for loops where appropriate
- [ ] Add `const` to methods that don't modify state
- [ ] Use uniform initialization `{}`
- [ ] Apply `override` keyword to virtual methods
- [ ] Replace magic numbers with named constants
- [ ] Add `[[nodiscard]]` to important return values

After refactoring:
- [ ] Code builds without warnings
- [ ] All tests still pass
- [ ] Code follows naming conventions
- [ ] Documentation updated
- [ ] Performance not degraded

### Output

- Refactored code following modern C++17 standards
- Build verification results
- Test results confirming functionality preserved
- List of changes made
- Performance impact assessment (if applicable)

### Skills Invoked

| Skill | Purpose |
|-------|--------|
| **cpp-refactoring-and-modernisation** | Refactor code |
| **cpp-development** | API and implementation guidance |

### Related Prompts

| Need | Use |
|------|-----|
| Generate tests | `prodanalyser-refactor1.prompt.md` (quick inline refactor) |
| Optimise performance | `optimise-critical.prompt.md` |
| Check safety | `check-safety.prompt.md` |

### Coding Standards Reference

**Must Read Before Refactoring:**
- [prodanalyser-cpp-standards.instructions.md](../instructions/prodanalyser-cpp-standards.instructions.md) - C++ style guide
- [cpp-core-guidelines-brief.instructions.md](../instructions/cpp-core-guidelines-brief.instructions.md) - C++ Core Guidelines- C++ best practices (brief)
#- [https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) - C++ best practices