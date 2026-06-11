---
applyTo: "src/CE/rpgen/**/*.cpp,src/CE/rpgen/**/*.h"
description: "C++ source file standards for CodeGen and ProdAnalyser. Apply when writing or reviewing C++ code in these directories."
---

# C++ Source File Standards for CodeGen and ProdAnalyser

This document defines coding standards for C++ source/implementation files.

---

## Scope and Legacy Code Policy

These standards apply to **all** files under `src/CE/rpgen/` — both new and existing legacy code.

- When **creating** a new file, apply all rules in full from the start.
- When **editing** an existing legacy file, bring every touched section up to these standards. Do not leave surrounding code in the old style if the surrounding code is being touched.
- Do not make large, behaviour-neutral style sweeps in the same commit as functional changes; separate refactoring commits are preferred.
- Older files may use `#ifndef` include guards, `C`-prefixed class names (`CValue`, `CWhileLoop`), and mixed `m_PascalCase` members — these are accepted in untouched code but must be modernised on contact.

---


## Naming Conventions
- Classes, structs and types use **PascalCase**: `MyClass`. Allow class names to use C-style prefixes: `CVariableBody`, `CArrayVariableHandle`, etc.
- Functions and methods use **camelCase**: `myFunc()`
- Variables use **camelCase**: `myVar`
- Member variables use **scope prefix convention** (`m_` prefix for member variables): `m_memberVariable`
- Global variables (if any) should be avoided, but if necessary, use `_` prefix: `_globalVariable`
- No `k_` or `k` prefix for constants (`const` and `constexpr`): `const float maxSpeed = 100.0;`
- Macros use **SCREAMING_SNAKE_CASE**: `MY_MACRO`
- Namespaces use **snake_case**
- Allow **template argument deduction**: `std::lock_guard lck(m_mutex);` instead of `std::lock_guard<decltype(m_mutex)> lck(m_mutex);`

### Classes, Structs and Types
- **PascalCase** for class and struct and type names: `class MyClass`, `struct Config`, `using NodeId = uint32_t;`
- Use descriptive, noun-based names
- Avoid abbreviations unless universally understood

```cpp
// ✅ GOOD
class PrivateHeap
{
};

class EncoderInterface
{
};

struct AxisConfiguration 
{
};

// ❌ BAD
class privateheap { };  // Wrong case
class AST { };          // Too abbreviated
class private_heap { }; // Wrong style
```

### Functions and Methods
- **camelCase** for function and method names: `calculatePosition()`, `getTarget()` 
- Use verb-based names describing the action
- Boolean-returning functions should be prefixed with `is`, `has`, `can`.

```cpp
// ✅ GOOD
void calculatePosition();
bool isEnabled() const noexcept;
float getVelocity() const;
void setTargetSpeed(float speed);
bool hasError() const;

// ❌ BAD
void CalculatePosition();  // Wrong case
bool enabled();            // Missing "is" prefix
float velocity();          // Unclear if getter or property
void speed(float s);       // Unclear setter
```

### Variables
- **camelCase** for local variables and parameters: `localVariable`, `parameterName`
- Scope prefix convention is used for member variables (prefix with `m_`): `m_memberVariable`
- Global variables (if any) should be avoided, but if necessary, use `_` prefix: `_globalVariable`
- Use descriptive names

```cpp
class PrivateHeap
{
private:
    float m_speed;              // Private member
    int m_encoderPosition;      // Private member
    bool m_isCalibrated;        // Private member

public:
    void setSpeed(float targetSpeed)  // Parameter
    {
        float acceleration = 10.0f;   // Local variable
        m_speed = targetSpeed;        // Member variable
    }
    size_t m_blockSize;         // Public member
};

// Loop counters - single letters acceptable
for (size_t i = 0; i < count; ++i)
{
    for (size_t j = 0; j < width; ++j)
    {
        // ...
    }
}
```
 
### Constants
- **camelCase** for constants. No `k_` or `k` prefix: `constexpr size_t maxSize = 1000;`


### Namespaces
- **snake_case** for namespaces: `namespace cce { }`
- Keep namespace names short and descriptive
- Avoid using `using namespace` in headers
- Namespaces are optional; classes at global scope are acceptable for this project

```cpp
// ✅ GOOD
namespace cce
{
namespace detail
{
    // Implementation details
}
}

// ✅ ALSO GOOD - Global scope (used in FreeListHeap/PrivateHeap)
class PrivateHeap
{
    // ...
};

// ❌ BAD
namespace CCE { }      // Wrong case
namespace very_long_namespace_name { } // Too verbose
```

### Type Aliases
- **PascalCase** for type aliases
- Use descriptive names that clarify intent

```cpp
// ✅ GOOD
using NodeId = uint32_t;
using CallbackFunction = std::function<void(ErrorCode)>;
using AxisArray = std::array<Axis, 2>;

// ❌ BAD
using nodeid = uint32_t;     // Wrong case
using CB = std::function<void(ErrorCode)>;  // Too abbreviated
```

### File Names
- **PascalCase** for file names.
- Match class name in content
- `.h` for headers, `.cpp` for implementation

```cpp
// ✅ GOOD
PrivateHeap.h
PrivateHeap.cpp
AbstractHeapInterface.h
RunConfig.h

// ❌ BAD
PrivateHeap.hpp  // Wrong extension
privateHeap.h  // Wrong case
Abstract-Node.h   // Wrong separator
```


---


## Code Organization

### Header File Structure
```cpp
//
// Copyright (c) 2026, FIS. All Rights Reserved.
//
// SequenceVisitor.h: interface for the CSequenceVisitor class.
//
//////////////////////////////////////////////////////////////////////

#pragma once  // Preferred over include guards

// 1. System includes
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

// 2. Third-party includes
#include <external_lib/header.hpp>

// 3. Project includes
#include "PrivateHeap.h"
#include "RunConfig.h"

// 4. Forward declarations (if needed)
class AbstractNode;

// 5. Constants and types
constexpr double defaultValue = 1.0;

enum class ControlMode
{
	Voltage,
	Current,
	Velocity,
	Position
};

// 6. Class declaration
// Note: protected/private data members may appear before the public interface.
class Node
{
protected:
	// Protected member variables (accessible to derived classes)
	float m_speed = 0.0f;
	float m_targetSpeed = 0.0f;
	ControlMode m_mode = ControlMode::Voltage;

private:
	// Private member variables
	bool m_isInitialised = false;
	std::unique_ptr<EncoderInterface> m_encoder;
	std::unique_ptr<GateDriver> m_driver;
	mutable std::mutex m_mutex;  // mutable allows locking in const methods

public:
	// Constructors and destructor
	Node();
	explicit Node(const RunConfig& config);
	virtual ~Node() noexcept;

	// Delete copy and move
	Node(const Node&) = delete;
	Node& operator=(const Node&) = delete;
	Node(Node&&) = delete;
	Node& operator=(Node&&) = delete;

	// Public methods - getters first, then setters, then actions
	[[nodiscard]] inline float getSpeed() const noexcept { return m_speed; }
	[[nodiscard]] ControlMode getMode() const;

	void setSpeed(float speed);
	void setMode(ControlMode mode);

	virtual void create();
	virtual void destroy();
	bool initialise();
	void update();

private:
	// Private methods
	void updateControl();
	bool validateSpeed(float speed) const;
};
```

### Implementation File Structure

> **Precompiled Header Rule**: `#include "stdafx.h"` **must be the very first `#include`** in every `.cpp` file that is compiled as part of a PCH-enabled project (i.e., virtually all `.cpp` files in `src/CE/rpgen/`). Nothing — not even a comment — should appear before it except the file-header copyright block. Placing another include before `stdafx.h` will break the PCH and cause rebuild failures.

```cpp
//
// Copyright (c) 2026, FIS. All Rights Reserved.
//
// SequenceVisitor.cpp: implementation of the CSequenceVisitor class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "SequenceVisitor.h"

#include "AbstractNode.h"

// System includes
#include <cmath>
#include <algorithm>

// Project includes
#include "RunConfig.h"
#include "utils/math_utils.h"

// Anonymous namespace for file-local helpers
namespace
{
	constexpr float speedLimit = 10000.0f;

	float clampSpeed(float speed)
	{
		return std::clamp(speed, -speedLimit, speedLimit);
	}
}

// Constructor implementation
Node::Node()
	: m_encoder(std::make_unique<EncoderInterface>()),
	m_driver(std::make_unique<GateDriver>())
{
}

// Method implementations
float Node::getSpeed() const
{
	return m_speed;
}

void Node::setSpeed(float speed)
{
	m_targetSpeed = clampSpeed(speed);
}

bool Node::initialise()
{
	if (m_isInitialised)
		return true;

	if (!m_encoder->initialise())
		return false;

	if (!m_driver->initialise())
		return false;

	m_isInitialised = true;
	return true;
}
```

---

## Documentation Standards

## File Header

For **new** files, always use the current calendar year and "FIS" as the copyright holder:

```cpp
//
// Copyright (c) 2026, FIS. All Rights Reserved.
//
// Value.cpp: implementation of the CValue class.
//
//////////////////////////////////////////////////////////////////////
```

Do **not** update the copyright year or company name in existing legacy files unless you are performing a dedicated copyright-update task — inadvertent changes obscure the real change history.

### Method Documentation
```cpp
// 
		// Remove the User Defined Function in the library
		virtual void RemoveUserDefinedFunction(const std::string& libraryName, const std::string& functionName) = 0;
```

### Inline Comments
```cpp
// Use comments to explain WHY, not WHAT
void calculateTorque()
{
	// Apply Clarke transform to convert three-phase to two-phase
	float alpha = current.a;
	float beta = (current.a + 2.0f * current.b) / sqrtf(3.0f);

	// Park transform to rotate into d-q frame
	// This allows independent control of torque and flux
	float d = alpha * cosf(theta) + beta * sinf(theta);
	float q = -alpha * sinf(theta) + beta * cosf(theta);

	// ✅ GOOD: Explains reasoning
	// Limit current to prevent overheating
	if (q > maxCurrent)
	{
		q = maxCurrent;
	}

	// ❌ BAD: States the obvious
	// Set q to max current
	if (q > maxCurrent)
	{
		q = maxCurrent;
	}
}
```

---

## Modern C++ Best Practices

### Initialization
```cpp
// ✅ GOOD - Assignment initialization for variables
int count = 0;
float speed = 100.0f;
std::size_t m_initialHeapSize = 0x8000;

// ✅ GOOD - Parenthesised initializer list in constructors
// Colon with first member, commas at end of lines
FreeListHeap::FreeListHeap(std::size_t sz)
	: m_fixedBlockSize(sz),
	m_blocksAllocated(0),
	m_freeList(nullptr)
{
}

// ✅ GOOD - Brace initialization for aggregates and containers
std::vector<int> values{1, 2, 3, 4, 5};

// ❌ BAD - Comma-leading initializer lists
FreeListHeap::FreeListHeap()
	: m_fixedBlockSize(0)
	, m_blocksAllocated(0)   // Wrong: comma at beginning
	, m_freeList(nullptr)
{
}
```

### Use Auto Appropriately
```cpp
// ✅ GOOD - Clear from context
auto values = std::vector<float>{1.0f, 2.0f, 3.0f};
auto motor = std::make_unique<MotorController>();
auto it = container.find(key);

// ✅ GOOD - Avoid repetition
std::map<std::string, std::unique_ptr<Motor>> motors;
auto it = motors.find("axis0");  // Clear and concise

// ⚠️ CAUTION - Type not obvious
auto result = complexCalculation();  // What type?

// ✅ BETTER - Explicit when unclear
float result = complexCalculation();
```

### Use Range-Based For Loops
```cpp
// ✅ GOOD - Range-based for
std::vector<Motor> motors;
for (const auto& motor : motors)
{
	motor.update();
}

// ✅ GOOD - Structured bindings (C++17)
std::map<int, Motor> motorMap;
for (const auto& [id, motor] : motorMap)
{
	std::cout << "Motor " << id << " speed: " << motor.getSpeed();
}

// ❌ BAD - Index-based when not needed
for (size_t i = 0; i < elements.size(); ++i)
{
	elements[i].update();
}
```

### Use constexpr and const
```cpp
// ✅ GOOD - constexpr for compile-time constants
constexpr float maxVoltage = 56.0f;
constexpr size_t bufferSize = 256;

// ✅ GOOD - constexpr functions
constexpr float degreesToRadians(float degrees)
{
	return degrees * 3.14159f / 180.0f;
}

// ✅ GOOD - const member functions (inline one-liners OK)
class Motor
{
public:
	[[nodiscard]] inline float getSpeed() const noexcept
	{
		return m_speed;
	}

	[[nodiscard]] inline bool isEnabled() const noexcept
	{
		return m_enabled;
	}

private:
	float m_speed;
	bool m_enabled;
};
```

### Use Smart Pointers
```cpp
// ✅ GOOD - Unique ownership
std::unique_ptr<Node> node = std::make_unique<Node>();

// ✅ GOOD - Shared ownership (use sparingly)
std::shared_ptr<Config> config = std::make_shared<Config>();

// ✅ GOOD - Non-owning reference
std::weak_ptr<Config> weakConfig = config;

// ❌ BAD - Raw pointer with ownership
Node* node = new Node();  // Who deletes this?
```

### Use Override and Final
```cpp
class AbstractNode
{
public:
	virtual void initialise() = 0;
	virtual float getSpeed() const = 0;
	virtual ~AbstractNode() = default;
};

// ✅ GOOD - Explicit override
class Node : public AbstractNode
{
public:
	void initialise() override  // Compiler verifies
	{
		// Implementation
	}

	int getPos() const override final  // Cannot override further
	{
		return m_pos;
	}

private:
	int m_pos;
};

// ❌ BAD - Typos undetected
class ConcreteNode : public AbstractNode
{
public:
	void initilise()  // Typo! Creates new function
	{
		// ...
	}
};
```

### Use [[nodiscard]] for Return Values
Mark functions with `[[nodiscard]]` when ignoring the return value is likely a bug.

```cpp
// ✅ GOOD - Prevents ignoring important return values
class Node
{
public:
	[[nodiscard]] bool initialise();      // Must check success
	[[nodiscard]] std::string getName() const; // Getter should be used
	[[nodiscard]] ErrorCode setName(const std::string& name); // Error must be handled

	void update();  // No return - no [[nodiscard]] needed
};

// Usage
if (!node.initialise())  // Compiler warns if unchecked
{
	handleError();
}

node.getId();  // Compiler warning: return value ignored
```

---

## Code Formatting

### Indentation and Spacing
- **Tabs** for indentation (no spaces)
- **Single space** after keywords: `if (`, `for (`, `while (`
- **No space** for function calls: `function(arg)`
- **Space around operators**: `a + b`, `x = y`, `i < n`

```cpp
// ✅ GOOD
if (isEnabled)
{
	float result = calculateSpeed(position, time);
	for (size_t i = 0; i < count; ++i)
	{
		process(data[i]);
	}
}

// ❌ BAD
if(isEnabled){
float result=calculateSpeed( position,time );
for(size_t i=0;i<count;++i){
process( data[ i ] );
}
}
```

### Braces
- **Allman style**: opening brace on its own line for functions, classes, and control structures
- Braces may be omitted for single-statement early returns or throws

```cpp
// ✅ GOOD - Allman style braces
void function()
{
	if (condition)
	{
		doSomething();
	}
}

class Node
{
	// ...
};

// ✅ GOOD - Braceless early returns/throws are allowed
if (size == 0)
	return nullptr;
if (block == nullptr)
	throw std::invalid_argument("null block");

// ❌ BAD - K&R style (opening brace on same line)
void function() {
	// ...
}
```

### Line Length
- **Maximum 120 characters** per line (aligned with project-wide standard)
- Break long lines logically at operators or after commas

```cpp
// ✅ GOOD - Readable line 
bool result = node.initialise() 
    && encoder.calibrate() 
    && driver.configure();

node.setParameters(
    targetSpeed,
    accelerationLimit,
    currentLimit
);

// ❌ BAD - Too long
bool result = node.initialise() && encoder.calibrate() && driver.configure() && system.start();
```

---

## General Guidelines

### Single Responsibility Principle
Each class/function should do one thing well.

```cpp
// ✅ GOOD - Focused classes
// 1. Data Object
struct Employee
{
    std::string m_name;
    double m_salary;
};

// 2. Persistence Handler
class EmployeeRepository
{
public:
    void save(const Employee& emp, const std::string& filename)
	{
        // Logic to save to file
    }
};

// 3. Presentation Handler
class EmployeePrinter
{
public:
    void print(const Employee& emp)
	{
        // Logic to print report
    }
};


// ❌ BAD - God class. Class has too many responsibilities (SRP violation)
class Employee
{
public:
    std::string m_name;
    double m_salary;

    // Responsibility 1: Core Logic/Data Management
    Employee(std::string n, double s) : m_name(n), m_salary(s)
	{
	}

    // Responsibility 2: Data Persistence (File I/O)
    // If the database or file format changes, this class must change.
    void saveToFile(const std::string& filename)
	{
        std::ofstream file(filename);
        file << m_name << " " << m_salary;
        file.close();
    }

    // Responsibility 3: Presentation/Reporting
    // If the UI or report style changes, this class must change.
    void printReport()
	{
        std::cout << "--- Employee Report ---" << std::endl;
        std::cout << "Name: " << m_name << "\nSalary: $" << m_salary << std::endl;
    }
};


```


### Avoid Magic Numbers
```cpp
// ✅ GOOD - Named constants
constexpr float maxCurrent = 60.0f;  // Amperes
constexpr int timeout = 1000;        // Milliseconds
constexpr size_t bufferSize = 256;   // Bytes

if (current > maxCurrent)
{
	shutdown();
}

// ❌ BAD - Magic numbers
if (current > 60.0f)  // What is 60?
{
	shutdown();
}

delay(1000);  // Milliseconds? Seconds?
```

### Keep Functions Short
- Aim for functions under 50 lines
- If longer, consider breaking into smaller functions
- Each function should do one thing

```cpp
// ✅ GOOD - Focused function
float calculateElectricalAngle(float mechanicalAngle, int polePairs)
{
	return mechanicalAngle * polePairs;
}

// ✅ GOOD - Composed from smaller functions
void updateMotor()
{
	readSensors();
	calculateControl();
	outputPWM();
}
```

---

## Error Handling

### Use Exceptions for Exceptional Conditions
```cpp
// ✅ GOOD - Exceptions for errors
void Motor::initialise()
{
	if (!hardware.isPresent())
		throw std::runtime_error("Motor hardware not found");

	if (!calibrate())
		throw std::runtime_error("Calibration failed");
}
```

### Return Error Codes for Expected Failures
```cpp
// ✅ GOOD - Error codes for expected cases
enum class ErrorCode
{
	Success,
	OutOfRange,
	NotInitialised,
	HardwareError
};

ErrorCode Motor::setSpeed(float speed)
{
	if (!m_isInitialised)
		return ErrorCode::NotInitialised;

	if (speed < minSpeed || speed > maxSpeed)
		return ErrorCode::OutOfRange;

	m_speed = speed;
	return ErrorCode::Success;
}
```

### Use std::optional for Optional Values
```cpp
// ✅ GOOD - Optional return
std::optional<float> Device::getTemperature() const
{
	if (!m_temperatureSensor.isValid())
		return std::nullopt;
	return m_temperatureSensor.read();
}

// Usage
if (auto temp = dev.getTemperature())
{
	std::cout << "Temperature: " << *temp;
}
else
{
	std::cout << "Temperature sensor unavailable";
}
```

---


## Performance Considerations

### Prefer Pass-by-const-reference for Large Objects
```cpp
// ✅ GOOD - Large objects by const reference
void processConfig(const MotorConfig& config);
void updateState(const std::vector<float>& samples);

// ✅ GOOD - Small objects by value
void setSpeed(float speed);
void setMode(ControlMode mode);
```

### Reserve Capacity for Vectors
```cpp
// ✅ GOOD - Pre-allocate
std::vector<float> samples;
samples.reserve(1000);  // Avoid reallocations
for (size_t i = 0; i < 1000; ++i)
{
	samples.push_back(readSample());
}

// ❌ LESS EFFICIENT - vector samples may reallocate multiple times
std::vector<float> samples;
for (size_t i = 0; i < 1000; ++i)
{
	samples.push_back(readSample());
}

```

### Use In-Place Construction
```cpp
// ✅ GOOD - Construct in place
std::vector<Node> nodes;
nodes.emplace_back(first);  // Construct directly in vector
nodes.emplace_back(second);

// ❌ LESS EFFICIENT - Temporary object
nodes.push_back(Node(first));  // Constructs then moves
```

### Avoid Premature Optimization
- Write clear, correct code first
- Profile before optimizing
- Optimize hot paths only

---

## Additional Style Guidelines

### Self-Contained Headers
Every header file should compile on its own without requiring specific include order.

```cpp
// ✅ GOOD - Self-contained header
#pragma once
#include <cstdint>
#include <string>

class MyClass
{
	std::string m_name;  // All dependencies included
};

// ❌ BAD - Requires user to include dependencies first
#pragma once

class MyClass
{
	std::string m_name;  // Compile error if <string> not included
};
```

### Include What You Use (IWYU)
If a source file uses a symbol, include the header that provides it directly.

```cpp
// ✅ GOOD - Explicit includes
#include "foo.h"
#include <vector>
std::vector<int> data;  // Always works

// ❌ BAD - Relies on transitive includes
#include "foo.h"
std::vector<int> data;  // Works only if foo.h includes <vector>
```

### Explicit Constructors
Single-argument constructors should be marked `explicit` to prevent accidental implicit conversions.

```cpp
// ✅ GOOD - Prevents accidental conversion
class Value
{
public:
	explicit Value(double v) : m_value(v) {}
	void setValue(Value v);
};

setValue(5.0);         // Compile error - good!
setValue(Value{5.0});  // OK - explicit and intentional

// ❌ BAD - Allows accidental conversion
class Value
{
	Value(double v) : m_value(v)
	{
	}
	void setValue(Value v);
};

setValue(5.0);         // BAD - 5.0 silently converts
setValue(Value{5.0});  // OK - explicit and intentional
```

### Prefer `using` over `typedef`
Modern `using` syntax is clearer and works with templates.

```cpp
// ✅ GOOD - Modern syntax
using Callback = std::function<void(ErrorCode)>;
using Buffer = std::array<uint8_t, 256>;

// Template aliases (only possible with 'using')
template<typename T>
using Vec = std::vector<T>;

// ❌ OLD STYLE
typedef std::function<void(ErrorCode)> Callback;
```

### Prefer Preincrement
Use `++i` instead of `i++` when the result isn't used. Preincrement is never slower and often faster for iterators.

```cpp
// ✅ GOOD - Preincrement
for (auto it = vec.begin(); it != vec.end(); ++it)
{
	// No unnecessary copy
}

for (int i = 0; i < 10; ++i)
{
	// Consistent style
}

// ❌ AVOID - Postincrement creates temporary
for (auto it = vec.begin(); it != vec.end(); it++)
{
	// it++ may copy for complex iterators
}
```

### Explicit Copy/Move Semantics
Every class should explicitly declare what copy/move operations it supports.

```cpp
// ✅ Copyable class
class Copyable
{
public:
	Copyable(const Copyable&) = default;
	Copyable& operator=(const Copyable&) = default;
};

// ✅ Move-only class (like std::unique_ptr)
class MoveOnly
{
public:
	MoveOnly(MoveOnly&&) = default;
	MoveOnly& operator=(MoveOnly&&) = default;
	MoveOnly(const MoveOnly&) = delete;
	MoveOnly& operator=(const MoveOnly&) = delete;
};

// ✅ Non-copyable, non-movable (like PrivateHeap, FreeListHeap)
class NoCopyOrMove
{
public:
	NoCopyOrMove(const NoCopyOrMove&) = delete;
	NoCopyOrMove& operator=(const NoCopyOrMove&) = delete;
	NoCopyOrMove(NoCopyOrMove&&) = delete;
	NoCopyOrMove& operator=(NoCopyOrMove&&) = delete;
};
```

---

### Rule of Five
If a class manages resources, it should explicitly declare or delete all five special member functions:
destructor, copy constructor, copy assignment operator, move constructor, and move assignment operator.

```cpp
// ✅ GOOD - Rule of Five
class ResourceManager
{	
public:
	ResourceManager();
	~ResourceManager() noexcept;

	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;
	ResourceManager(ResourceManager&&) = delete;
	ResourceManager& operator=(ResourceManager&&) = delete;
};
```

## Protected Inheritance and Access

### Protected Members
Use `protected` access for member variables that derived classes need to access or modify directly.

```cpp
// ✅ GOOD - Protected members for derived class access (as in PrivateHeap)
class PrivateHeap
{
protected:
	std::size_t m_initialHeapSize = 0x8000;
	std::size_t m_maxHeapSize = 0;
	DWORD m_options = 0;
	HANDLE m_handle;

public:
	virtual void create();
	virtual void destroy();
	[[nodiscard]] virtual void* allocate(std::size_t size);
	virtual void free(void* block);
};
```

### Protected Inheritance
Use `protected` inheritance when a derived class uses a base class as an implementation detail and does not want to expose the base class interface publicly.

```cpp
// ✅ GOOD - Protected inheritance (as in FreeListHeap)
template <class BaseHeap>
class FreeListHeap : protected BaseHeap
{
	// BaseHeap's public interface is not directly accessible
	// through FreeListHeap; it is used internally.
};
```

---

## Mutable Members for Const-Correctness

Use `mutable` for synchronisation primitives (e.g. `std::mutex`) so that `const` member functions can still acquire locks.

```cpp
// ✅ GOOD - mutable mutex allows const methods to lock
class FreeListHeap
{
private:
	mutable std::mutex m_mutex;
	FreeBlock* m_freeList;
	std::size_t m_blocksAllocated;

public:
	[[nodiscard]] std::size_t getBlocksAllocated() const
	{
		std::lock_guard lck(m_mutex);  // OK: m_mutex is mutable
		return m_blocksAllocated;
	}
};
```

---

## Visitor Pattern

The codebase uses the Visitor pattern extensively (e.g. `IInternalVariableVisitor`, `CSyntaxCheckingVisitor`). Follow these conventions when implementing or extending visitors:

### Use `CPartialVisitor` as the Base
When creating a new visitor class, **prefer inheriting from `CPartialVisitor`** (or the appropriate domain-specific partial-visitor base) rather than directly from the visitor interface. `CPartialVisitor` provides no-op default implementations for every `visit()` overload, so a concrete visitor only needs to override the cases it cares about.

```cpp
// ✅ GOOD - only override what this visitor needs
class MyAnalysisVisitor : public CPartialVisitor
{
public:
	void visit(CWhileLoop& node) override;
	void visit(CIfStatement& node) override;
};

// ❌ AVOID - forces implementing every visit() overload
class MyAnalysisVisitor : public IInternalVariableVisitor
{
public:
	void visit(CWhileLoop& node) override;
	void visit(CIfStatement& node) override;
	// ... dozens of other required overrides ...
};
```

### `accept()` / `visit()` Naming
- `accept(IInternalVariableVisitor& visitor)` — always takes the visitor by reference, always non-`const`.
- `visit(CConcreteNode& node)` — overloads are named `visit`, parameter is a non-`const` reference to the concrete node type.
- Use `delegateSkippingBody()` for visitors that need to traverse child nodes while bypassing the body subtree (e.g. in loop constructs).

### Double-Dispatch via `accept()`
Every AST node must implement `accept()` to dispatch to the visitor:

```cpp
// ✅ GOOD
void CWhileLoop::accept(IInternalVariableVisitor& visitor)
{
	visitor.visit(*this);
}
```

---

## Inline Keyword on Trivial Getters

Use explicit `inline` on trivial getter functions defined in the class body, even though in-class definitions are implicitly inline. This makes the intent clear.

```cpp
// ✅ GOOD - Explicit inline on trivial getters
class FreeListHeap
{
public:
	[[nodiscard]] inline std::size_t getBlockSize() const noexcept
	{
		return m_fixedBlockSize;
	}
};
```

---

## Summary Checklist

### Every Code Change Should:
- [ ] Follow naming conventions consistently
- [ ] Include appropriate documentation
- [ ] Use modern C++ features (C++17 minimum)
- [ ] Handle errors appropriately
- [ ] Avoid raw pointers for ownership
- [ ] Use const correctness
- [ ] initialise all variables
- [ ] Keep functions focused and short
- [ ] Avoid magic numbers
- [ ] Be formatted consistently
- [ ] Bring touched legacy code up to these standards
- [ ] Use correct copyright header (current year, "FIS") on new files
- [ ] Place `#include "stdafx.h"` first in every `.cpp`
- [ ] Inherit from `CPartialVisitor` when creating new visitor classes

---

*This guide should be followed for all C++ code in the project. Consistency is key to maintainability.*