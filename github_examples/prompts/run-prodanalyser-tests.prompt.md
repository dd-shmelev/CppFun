---
name: run-prodanalyser-tests
description: 'Build (if needed) and run gtest_ProdAnalyserClasses, then report failures'
agent: agent
---

# Run ProdAnalyser Unit Tests

Run the **gtest_ProdAnalyserClasses** test executable and produce a structured failure report.

---

## 1 — Get test data and locate the test binary

Find `gtest_ProdAnalyserClasses.exe` under the b2 build output tree. It should be here if you have built the tests at least once:
`b2_build\CE\rpgen\gtest_ProdAnalyserClasses\msvc-14.3\release\address-model-64\architecture-x86\cxxstd-17-iso\threading-multi`
or
`b2_build\CE\rpgen\gtest_ProdAnalyserClasses\msvc-14.5\release\address-model-64\architecture-x86\cxxstd-17-iso\threading-multi`
depending on a version of MSVC you have.

If the binary does not exist, build it first from `src/`:

```bat
cd src
b2 -j32 define=DISABLE_RT_TESTS define=DISABLE_UNRELIABLE_TESTS cxxstd=17 --toolset=msvc --build-type=complete architecture=x86 address-model=64 release CE/rpgen/gtest_ProdAnalyserClasses
```

## 2 — Set the runtime PATH

The test binary needs several DLLs on PATH. Set them **before** running, from the repository root:

```powershell
$repoRoot = (Get-Location).Path
$env:PATH = "$env:BUILDTOOLS\lz4-1.9.4\lib64\v143;$env:BUILDTOOLS\pugixml-1.13\libs\dynamic\release\x64;$repoRoot\b2_build\CE\CommonServices\msvc-14.5\release\address-model-64\architecture-x86\cxxstd-17-iso\threading-multi;$repoRoot\bin\CE\release\engine\bin64;$repoRoot\bin\Generic\release\bin64;$env:PATH"
```

> **Note:** `%BUILDTOOLS%` must be set in your environment. If it is not, substitute the absolute path to the build tools directory.

## 3 — Execute the tests

First navigate to the directory containing the binary:

```bat
cd b2_build\CE\rpgen\gtest_ProdAnalyserClasses\msvc-14.3\release\address-model-64\architecture-x86\cxxstd-17-iso\threading-multi
```
or 
```bat
cd b2_build\CE\rpgen\gtest_ProdAnalyserClasses\msvc-14.5\release\address-model-64\architecture-x86\cxxstd-17-iso\threading-multi
```

Run all tests (standard single-pass):

```bat
.\gtest_ProdAnalyserClasses.exe
```

Or run only previously-failed tests:

```bat
.\gtest_ProdAnalyserClasses.exe --gtest_filter="<TestSuite.TestName>:..."
```

**Reliability check** (optional — use after adding new tests to catch order-dependent failures, output redirected to `reliability_check.txt`):

```bat
.\gtest_ProdAnalyserClasses.exe --gtest_shuffle --gtest_repeat=5 --gtest_output=txt:..\..\..\..\..\..\reliability_check.txt
```

> If the process exits with a non-zero code but prints no test results, the binary crashed before the test runner started (e.g. static initialiser failure or missing DLL). Check that Step 2 PATH is set correctly and re-run with a debugger or `dumpbin /dependents` to identify the missing dependency.

## 4 — Report results

After the run completes, produce a **Markdown failure report** with the following structure:

### 4.1 Summary table

| Metric | Value |
|--------|-------|
| Total tests | _N_ |
| Passed | _N_ |
| Failed | _N_ |
| Skipped / Disabled | _N_ |
| Duration | _N_ ms |

### 4.2 Failure categories

Group every failed test into one of these root-cause categories and list the tests in each group:

| Category | Description |
|----------|-------------|
| **Missing runtime executable** | Test fixture constructor throws because a required `.exe` (e.g. `AdminServer.exe`) is absent. |
| **Missing test data** | A `boost::filesystem::exists()` check fails for a required data file (e.g. `BASE#udf.xml`). |
| **Environment / config error** | Environment variable or config-file value is missing (e.g. `VC_VERSION_NUMBER`). |
| **Assertion failure** | A `EXPECT_*` / `ASSERT_*` macro fires with an unexpected value. |
| **Exception in test body** | A C++ exception (`std::exception`, SEH) is thrown during the test body that is not an assertion. |
| **Other / Unknown** | Anything that does not fit the above categories. |

### 4.3 Per-failure detail

For **each** failed test emit:

- **Test name** — fully qualified `TestSuite.TestName`
- **Category** — from the table above
- **Error message** — the literal GTest error output (file, line, message)
- **Suggested fix** — a one-line actionable suggestion. If the fix requires changing production code, note that `@ProdAnalyser-Developer` should handle it. If the fix requires changing test code, apply it directly.

### 4.4 Recommended next steps

Provide a short prioritised list of actions that would fix the largest number of failures first.
