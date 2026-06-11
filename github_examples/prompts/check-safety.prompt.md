---
name: check-safety
description: 'Perform a safety check on a specific module'
agent: agent
---
I want you to perform a safety analysis on a specific module file provided by the user (or the active file).

Check for:
1. **Null Dereferences**: Pointers used without checking.
2. **Buffer Overflows**: Unbounded array access or unsafe string operations.
3. **Exception Safety**: Resource leaks or inconsistent state in case of exceptions.
4. **Floating Point Safety**: Division by zero or likely NaN propagation.
5. **Deadlocks**: Potential lock ordering issues.
6. **Race Conditions**: Shared variables accessed without locks/interrupt protection.

Output a Markdown report with a "Risk Level" (Low/Medium/High) for each finding.
