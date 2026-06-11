---
description: "Prophet language reference"
---

# Prophet Language Reference for ProdAnalyser / CodeGen

Prophet is the actuarial formula language used inside Prophet products and modules. It resembles Visual Basic but has domain-specific concepts: a monthly projection time index `t`, model-point data, mortality tables, and two distinct formula styles. Prophet language is **case-insensitive**.

  Use this reference when parsing, analysing, or generating Prophet code.

---

## 1. Variable Definition Types

Each product variable (`ProdVar`) uses exactly one of the following definition
nodes inside its XML:

| XML node | Meaning |
|---|---|
| `<Formula type="Formula">` | Standard formula — a single expression |
| `<Formula type="TDepExtendedFormula">` | Extended formula — multi-statement procedural body |
| `<Formula type="ExtendedFormula">` | Extended formula (non-time-dependent variant) |
| `<ConstantVariable><NumVal>…</NumVal>` | Literal numeric constant |
| `<ConstantVariable><TextVal>…</TextVal>` | Literal text constant |
| `<ModelPointVariable type="ModelPoint"/>` | Read from the current model-point record |
| `<MortalityTable tableName="…" …/>` | Actuarial mortality table lookup |
| `<BasicTableVariable type="Global"/>` | Read from a global run parameter table |
| `<BasicTableVariable type="Parameter"/>` | Read from a product parameter table |
| `<ModuleInput isTDep="0"/>` | Module input — value supplied by the parent product; non-time-dependent |
| `<ModuleInput isTDep="1"/>` | Module input — time-dependent; the parent passes a separate value at each `t` |

Variable metadata attributes on `<Variable>`:

```xml
<Variable
  name="VAR"
  description="Human readable description"
  dataType="Number"           <!-- Number | Text -->
  isCumulative="1"            <!-- 1 = aggregated across model points -->
  isDynCalc="1"               <!-- 1 = recalculated each dynamic loop -->
  isDynMP="0"                 <!-- 1 = this MP variable drives dynamic adj -->
  xMultAsNumOfPolicies="0"
  accountingType="RevenueAccount"  <!-- BalanceSheet | RevenueAccount -->
  textOutput="0"
/>
```

Array (dimensioned) variables carry one or more `<DimensionName>` children:

```xml
<Variable name="EXP_REC_M" dataType="Number" …>
  <DimensionName>SICK_MTHS</DimensionName>
</Variable>
```

---

## 2. Standard Formula Syntax

A standard formula is a **single expression** — the value the variable takes at each projection step `t`. `t` is the monthly projection index (always integer). Whitespace and newlines are insignificant; the expression may span multiple lines.

### 2.1  Time indexing

```
VAR(t)          -- value at current step
VAR(t-1)        -- prior step  (recursive look-back)
VAR(t+1)        -- next step   (used in back-projections)
VAR(0)          -- value at t=0  (policy inception)
```

### 2.2  Conditional expression — `IF … THEN … ELSE IF … THEN … ELSE`

When used in a standard formula (as opposed to extended formula) the entire `IF` construct is an **expression**, not a statement.  Every branch
must produce a value of the same type.  There is no `END IF`.

```prophet
IF t = 0 THEN
  0
ELSE IF t > POL_TERM_M THEN
  0
ELSE
  SOME_VAR(t-1) * GROWTH_FACTOR(t)
```

Conditions can use `AND` / `OR` and span multiple lines:

```prophet
IF DYNAMIC_RUN = 1 AND DYNAMIC_PERIOD(LEVEL_NUMBER) <> 0
AND FIRST_MODEL_POINT = 1 AND MOD_POINT_NO > 0 THEN
  WARNING("Dynamic indicator not set")
ELSE
  0
```

### 2.3  Arithmetic operators

| Operator | Meaning |
|---|---|
| `+` `-` `*` `/` | Standard arithmetic |
| `%` | Modulus (alternative to `MOD()` function) |
| `^` | Exponentiation — e.g. `(1+r) ^ (1/12)` |
| `-` (unary) | Negation — can appear at the start of a term |

### 2.4  Comparison and logical operators

```
=   <>   <   >   <=   >=
AND    OR    NOT
```

Alternative spellings accepted by the parser:

| Standard | Alternatives |
|---|---|
| `=` | `EQ` |
| `<>` | `NE`, `!=` |
| `<` | `LT` |
| `>` | `GT` |
| `<=` | `LE` |
| `>=` | `GE` |
| `NOT` | `!` |
| `AND` | `&&` |
| `OR` | `\|\|` |

### 2.5  Operator precedence (lowest to highest)

| Precedence | Operators | Associativity |
|---|---|---|
| 1 (lowest) | `OR` | left |
| 2 | `AND` | left |
| 3 | `NOT` | unary prefix |
| 4 | `=` `<>` `<` `>` `<=` `>=` | left |
| 5 | `+` `-` | left |
| 6 | `*` `/` `%` | left |
| 7 | `^` | left |
| 8 | `\` (chain) | left |
| 9 | unary `-` | prefix |
| 10 | `.` (member access) | left |
| 11 (highest) | `()` literals identifiers | — |

### 2.6  Brackets — `()`, `[]`, `{}`

All three bracket pairs are **interchangeable** in the parser.  `[` and `{` are
treated as `(`, and `]` and `}` as `)`.  Convention: `()` for calls/indexing,
`[]` for visual grouping of sub-expressions.

### 2.7  Comments

A semicolon `;` begins a **line comment**.  Everything from `;` to end-of-line
is ignored.

```prophet
0
; This variable is intentionally zero for this product.
; Expand if required.
```

### 2.8  String literals

Enclosed in double quotes:  `"SOME_TABLE_NAME"`,  `"DEFER_PER_M must be 0,1,2,3,6,12,18 or 24"`

---

## 3. Built-in Functions

### 3.1  Math

```prophet
ABS(x)            -- absolute value
INT(x)            -- truncate to integer
ROUND(x)          -- round to nearest integer
FRACT(x)          -- fractional part
EXP(x)            -- e^x
LOG(x)            -- base-10 logarithm
LN(x)             -- natural logarithm
SIN(x) COS(x) TAN(x)
ASIN(x) ACOS(x) ATAN(x) ATAN2(x,y)
SINH(x) COSH(x) TANH(x)
ASINH(x) ACOSH(x)
MOD(a, b)              -- a mod b  (e.g. MOD(t+10, 12) + 1)
MAX(a, b)              -- maximum of two scalars
MIN(a, b)              -- minimum of two scalars
MULT(a, b)             -- product (multi-argument version)
mult(a, b)             -- 1 if b divides a exactly, else 0  (divisibility test)
CUMULATIVE_NORMAL(x)   -- standard normal CDF Φ(x)
```

### 3.2  Actuarial / projection

```prophet
INTERP(Y_VAR(t), 12)
  -- linearly interpolate an annual variable Y_VAR to monthly steps;
  --   second arg is periods-per-year (always 12 in monthly models)

POLICY_YEAR(t)
  -- integer policy year corresponding to step t

SUM(expr, tStart, tEnd)
  -- summation of an expression over a range of t values

PROD(expr, tStart, tEnd)
  -- product over a range

MORT_RATE(table_name, age, select_period)
  -- look up a mortality rate; select_period = -1 means ultimate table

IN_MEMORY_START_T(0)
  -- returns the value of VAR at the in-memory start point;
  -- added to initialise t=0 variables in in-memory dynamic runs

-- Variable time-step functions (used in asset/DFA models with irregular step sizes)
CALC_STEP(t)         -- duration of the current calculation period in months
CALC_STEP_YR(t)      -- duration in years (= CALC_STEP(t) / 12)
T_LASTCALC_A(t)      -- value of t at the previous asset calculation step
T_IDX(t)             -- index of t in the ordered time-step array (0-based)
CALENDAR_MTH(t)      -- calendar month at time t  (1–12)
CALENDAR_YR(t)       -- calendar year at time t
```

### 3.3  Table reads (standard formula body)

```prophet
READ_GLOBAL("VAR")       -- read scalar from the global table
READ_PARAMETER("VAR")    -- read scalar from the parameter table
READ_TABLE_ROW(table, key)    -- read a numeric row from a named table
READ_TABLE_ROW_TEXT(table, key)
READ_MORT_TABLE(name, age)
READ_MODEL_POINT(field, type) -- read a field from the model-point record
READ_GENERIC_TABLE(file_var, default, row, field)
  -- read a numeric field from a named asset/data file table;
  --   file_var is a Text variable holding the file name
  --   default: "N" = no default, "Y" = use 0 as default, "999" = use 999
  --   row: numeric row index OR a Text key string (e.g. "CP_DATE")
  --   field: column name string
READ_GENERIC_TABLE_TEXT(file_var, default, row, field)
  -- same but returns a Text value
```

### 3.4  Error / diagnostic

```prophet
ERROR("message")    -- raises a run-time error and halts projection
WARNING("message")  -- logs a warning and returns 0
```

### 3.5  Array functions

```prophet
ARRAY_SUM(VAR, from, to)
ARRAY_PROD(VAR, from, to)
ARRAY_MIN(VAR, from, to)
ARRAY_MAX(VAR, from, to)
ARRAY_SIZE(VAR)
ARRAY_LBOUND(VAR)  ARRAY_UBOUND(VAR)
```

### 3.6  String manipulation

```prophet
LENGTH(text)             -- number of characters in a text string
LEFT(text, n)            -- first n characters
RIGHT(text, n)           -- last n characters
SUBSTR(text, start, end) -- substring from position start to end (1-based, inclusive)
TEXT_TO_NUM(text)        -- convert a text representation of a number to Number
```

These can be used in extended formulas to parse encoded text fields:

```prophet
Code_Method := SUBSTR(RESULT_CODE_TEXT, (Idx_Code-1)*8 + 1, (Idx_Code-1)*8 + 4)
Code_Value  := TEXT_TO_NUM( SUBSTR(Weight_Text, Code_Value_Start, Code_Value_End) )
```

### 3.7  Text / enum conversion

```prophet
NUM_TO_TEXT(n, decimals)          -- convert number to text string
ENUM_TO_TEXT(enum_val)
ENUM_TO_INT(eNAME.ElementName)    -- convert enum element to integer
                                  -- e.g. ENUM_TO_INT(eBOOL.isTrue)
                                  --      ENUM_TO_INT(eDAYS_IN_MONTH.Actual)
                                  --      ENUM_TO_INT(eLIFE_STATUS_TYPE.LastSurv)
INT_TO_ENUM(n, eNAME)             -- convert integer n to the named enum type
                                  -- e.g. INT_TO_ENUM(INT(COI_METHOD), eCOI_MONTHLY_METHOD)
ENUM_SIZE("ENUM_NAME")
```

Enum type names are sometimes prefixed with `e` (e.g. `eBOOL`, `eCOI_MONTHLY_METHOD`,
`eDAYS_IN_MONTH`, `eLIFE_STATUS_TYPE`, `eAG9B_METHOD`), but it is not mandatory.  Each element is
accessed with a dot: `eNAME.ElementName`.  In extended formulas a variable can be declared with an enum type and compared directly against its elements:

```prophet
Private monthlyMethod As eCOI_MONTHLY_METHOD
monthlyMethod := INT_TO_ENUM(INT(COI_ANN_TO_MTHLY_METHOD), eCOI_MONTHLY_METHOD)

If monthlyMethod = eCOI_MONTHLY_METHOD.Linear Then ...
ElseIf monthlyMethod = eCOI_MONTHLY_METHOD.Exponential Then ...
EndIf
```

---

## 4. System Variables (read-only)

These are engine-supplied globals always accessible in any formula:

| Name | Type | Meaning |
|---|---|---|
| `t` | Number | Current monthly projection step (0 = policy start) |
| `SIMULATION` | Number | Stochastic simulation number |
| `RUN_NUMBER` | Number | Run identifier |
| `SPCODE` | Number | Sub-product code of current model point |
| `MOD_POINT_NO` | Number | Model point sequence number |
| `VALN_YEAR` | Number | Valuation year |
| `VALN_MONTH` | Number | Valuation month |
| `VALN_DAY` | Number | Valuation day |
| `START_YEAR` | Number | Projection start year |
| `START_MONTH` | Number | Projection start month |
| `COM_YEAR_END` | Number | Company year-end month |
| `LEVEL_NUMBER` | Number | Nesting level in a nested run |
| `DYNAMIC_RUN` | Number | 1 if running a dynamic projection |
| `DYNAMIC_PERIOD(level)` | Number | Dynamic loop period for a given nesting level |
| `IN_LOOP_AT_START` | Number | 1 during the loop-at-start phase |
| `IN_LOOP_AT_END` | Number | 1 during the loop-at-end phase |
| `IN_FIRST_MAIN_LOOP` | Number | 1 during the first main dynamic loop |
| `IN_LAST_MAIN_LOOP` | Number | 1 during the last main dynamic loop |
| `CURR_DYN_START_T` | Number | Value of t at the start of the current dynamic loop |
| `FIRST_CALC` | Number | 1 on the very first calculation of each MP |
| `FIRST_MODEL_POINT` | Number | 1 when processing the first model point |
| `LAST_MODEL_POINT` | Number | 1 when processing the last model point |
| `FUT_ACCUM_Y` | Number | Future accumulation years |
| `LAST_SPCODE_FOR_EXISTING_BUS` | Number | Last SPCODE for existing business |
| `NEW_BUSINESS_METHOD` | Number | New-business accumulation method |
| `IMD_PRODUCT` | Number | 1 if in-memory dynamic is active for this product |
| `IGNORE_MODEL_POINT` | Number | 1 to skip the current model point |
| `ITERATION` | Number | Iteration counter |
| `PROJ_TERM_M` | Number | Projection term in months (`= PROJ_TERM_Y * 12`) |
| `CURR_MODULE_START_T` | Number | Value of `t` at which the current module began its calculation window |
| `MODULE_NAME` | Text | Name of the current module |
| `FLAG_FALSE` | Number | Conventional FALSE (0) |
| `FLAG_TRUE` | Number | Conventional TRUE (1) |
| `SYS_CALCSTEP` | Number | Monthly time-steps in the current calculation period; look back one period: `VAR(t-SYS_CALCSTEP)` |

---

## 5. Typical Standard Formula Patterns

### 5.1  Simple alias

```prophet
ANNUAL_PREM
```

### 5.2  Boundary guard then expression

```prophet
IF D_VAL(t) > 0 THEN
  N_VAL(t) / D_VAL(t)
ELSE
  0
```

### 5.3  t=0 initialisation + recursive accumulation

```prophet
IF t = 0 THEN
  0
ELSE
  C_MATHRES_IF(t-1) + PREM_INC(t) - O_EXP(t)
```

### 5.4  Carry a value forward until an annual trigger

```prophet
IF t = 0 OR t > POL_TERM_M THEN
  0
ELSE IF mult(t+11, 12) THEN
  Q_EXP(t)          -- recalculate annually
ELSE
  ANN_DEATH(t-1)    -- carry prior value
```

### 5.5  Back-projection — projecting backwards from a terminal condition at `t = PROJ_TERM_Y * 12`:

```prophet
IF t = PROJ_TERM_Y * 12 OR t < DUR_M THEN
  0
ELSE
  (BRV_VAL_1(t+1) + DEATH_OUTGO(t+1) + O_EXP(t+1) - PREM_INC(t+1))
  / (1 + M_BRV_INT1(t+1))
```

### 5.6  Multi-branch ladder

```prophet
IF t <= 12 THEN
  YR1_LAPSE_PC * YR1_LAPSE_SY
ELSE IF t <= 24 THEN
  YR2_LAPSE_PC * YR2_LAPSE_SY
ELSE
  YR3_LAPSE_PC * YR3_LAPSE_SY
```

### 5.7  Divisibility / monthly-to-annual conversion

```prophet
IF t = 0 THEN
  0
ELSE IF mult(t * PREM_FREQ, 12) OR t = POL_TERM_M THEN
  D_VAL(t)
ELSE
  0
```

### 5.8  Interpolation from annual to monthly

```prophet
IF t > POL_TERM_M THEN
  0
ELSE IF t > POL_TERM_Y * 12 THEN
  (Y_ABAR_VAL(POL_TERM_Y * 12) * (POL_TERM_M - t)
  + Y_ABAR_VAL(POL_TERM_M) * (t - POL_TERM_Y * 12)) / ADD_TERM_M
ELSE
  INTERP(Y_ABAR_VAL(t), 12)
```

### 5.9  Accessing extended-formula outputs (dot notation)

When an extended formula variable declares `Public` arrays, other standard
formulas access them with `VAR(t).PublicName(index)`:

```prophet
IF sick_mths <= SICKMTHS_DIM THEN
  EXP_REC_READ(t).EXP_REC_M(sick_mths)
ELSE
  EXP_REC_ULT(t)
```

A variable declared with `<DimensionName>` is evaluated once per element;
the dimension index is the lower-case dimension name (e.g. `sick_mths`).

### 5.10  Dynamic / in-memory markers

```prophet
ABAR_VAL(0)
+ IN_MEMORY_START_T(0)
```

`IN_MEMORY_START_T(0)` forces re-initialisation when an in-memory dynamic run restarts the projection.

### 5.11  Validation / check variables

```prophet
IF PREM_FREQ = 1 OR PREM_FREQ = 2 OR PREM_FREQ = 4
OR PREM_FREQ = 6 OR PREM_FREQ = 12 THEN
  0
ELSE
  ERROR("PREM_FREQ must have a value of 1,2,4,6 or 12")
```

### 5.12  Switch expression

```prophet
SWITCH(PREM_FREQ)
  CASE 1: ANNUAL_PREM
  CASE 2: ANNUAL_PREM / 2
  CASE 12: ANNUAL_PREM / 12
  CASE ELSE: 0
ENDSWITCH
```

Each `CASE` label can be a literal constant, an enum element (`eNAME.Element`),
or a variable reference.  `CASE ELSE` provides the default.

### 5.13  Mapped explicit index (`->` operator)

The `->` operator maps an expression to a named lookup string, used in
function arguments where the engine needs both a value and a label:

```prophet
READ_TABLE(TABLE_NAME, ROW_INDEX -> "ColumnName")
```

---

## 6. Extended Formula Syntax

Extended formulas use a **procedural VB-like language**.  They can:
- declare local and public (output) variables
- assign values imperatively
- use `For … Next` and `Do ... While`loops and `If … Then … EndIf` blocks and `SWITCH` statements
- populate array outputs that other standard formulas can read

### 6.1  Variable declarations

```prophet
Public  AR(0)     As Number  -- output 1D array, readable by other vars
Public  B(0,0)              As Number  -- output 2D array
Public  C(0,0,0)            As Number  -- output 3D array
Public  D(0,0,0,0)          As Number  -- output 4D array
Public  E(100)              As Text
Public  SCALAR_NAME           As Number  -- output scalar (no parens)
Public Persistent VAR(0)      As Number  -- persists value across t steps (TDepExtendedFormula only)
Public Dynamic Persistent VAR1(0,0,0) As Number  -- persists AND recalculated each dynamic loop
Private VAR2                   As Number  -- local scalar, not visible outside
Private VAR3                   As Integer -- integer-typed scalar
Private VAR4(0)                As Number  -- local 1D array
Private VAR5(0,0)              As Number  -- local 2D array
Private VAR6                   As Text
Private VAR7                   As Real    -- alias for Number
Private VAR8                   As eNAME   -- local typed enum variable
Private i, j                   As Number  -- multiple variables declared on one line
Parameter P                    As Number  -- run-time parameter (set externally)
Private_Local X                As Number  -- local to the current formula scope
```

Declaration modifiers: `Public`, `Private`, `Parameter`, `Private_Local`, and
(in UDFs) `Local`.  Persistence modifiers: `Persistent`, `Dynamic_Persistent`.
Both `Public` and `Private` accept persistence modifiers.

Type keywords: `Number`, `Integer`, `Real` (alias for Number), `Text`, or an
enum type name.  Type annotations are **case-insensitive**.

**Constrained declarations** — the parser supports constraining a variable's
valid values:

```prophet
Private Method As Number Constraint(1, 2, 3)              -- only allows values 1, 2, or 3
Private Idx    As Number Variable_Constraint(MAX_IDX)     -- range bound by another variable
```

For multi-dimensional arrays, declare with `(0,…)` placeholders then size at runtime:

```prophet
Public  AnnualBaseRates(0,0) As Number
Private lumpGteePv(0,0)      As Number
ARRAY_INITIALISE(AnnualBaseRates, rows, cols)
lumpGteePv(row, col) := expr  -- 2D element access
```

`Public Persistent` arrays survive from one `t` step to the next without the formula body needing to carry them forward.  This is used in `TDepExtendedFormula` variables where the carry-forward is done explicitly in a guarded block:

```prophet
Public Persistent BOND_ABV_SL(0) As Number

; Carry forward from previous calc step:
If t > 0 Then
  For Seg := NO_BOND_SEGS(t) To 1 Step -1
    BOND_ABV_SL(Seg) := A_BOND_AMORT(t-SYS_CALCSTEP).BOND_ABV_SL(Seg)
  Next
EndIf
```

The `initial_size` argument is an expression evaluated once; it sets the upper
bound.

### 6.2  Assignment

Use `:=` (never `=` — that is comparison):

```prophet
Array_Limit := SICKMTHS_DIM
Table_Name  := "CID_R_M" + NUM_TO_TEXT(Idx, 0)
EXP_REC_M(Idx) := MORT_RATE(Table_Name, AGE_AT_ENTRY + POLICY_YEAR(t) - 1, -1)
```

### 6.3  Conditional block

```prophet
If condition Then
  statements
Else
  statements
EndIf
```

Multi-branch using `ElseIf` (one word, mixed case):

```prophet
If monthlyMethod = eCOI_MONTHLY_METHOD.Linear Then
  coiMonthly(i-1,j) := coiAnnual(i-1,j) / 12
ElseIf monthlyMethod = eCOI_MONTHLY_METHOD.Balducci Then
  coiMonthly(i-1,j) := coiAnnual(i-1,j) / 12 / (1 - (coiAnnual(i-1,j) / 12))
ElseIf monthlyMethod = eCOI_MONTHLY_METHOD.Exponential Then
  coiMonthly(i-1,j) := 1 - ((1 - coiAnnual(i-1,j))^(1/12))
Else
  coiMonthly(i-1,j) := coiAnnual(i-1,j)
EndIf
```

`If` blocks can be nested (see complete example in 6.5).

`If … Then … EndIf` without an `Else` branch is valid — the else clause is
optional in extended formulas (unlike standard formula `IF` expressions which
always require `ELSE`).

### 6.4  For loop

```prophet
For Idx := 1 To Array_Limit
  statements
Next
```

Optional `Step` for non-unit or downward iteration:

```prophet
For tt := POL_TERM_M - 1 To 0 Step -1
  lumpGteePv(lumpTt, tt) := ...
Next
```

Ranges can use expressions, including fractional starts:

```prophet
For Idx := SICKMTHS_DIM/12 + 1 To Array_Limit
  ...
Next
```

### 6.4b  For Each loop

`For Each` iterates over every element of a dimension or enumeration:

```prophet
For Each element
  ; element takes each value in turn
  Total := Total + Values(element)
Next
```

### 6.4c  Parallel For (`PFor`)

`PFor` has the same syntax as `For` but hints to the engine that iterations are independent and may be parallelised:

```prophet
PFor Idx := 1 To ArraySize
  Results(Idx) := HeavyCalc(Idx)
Next
```

### 6.5  Complete extended formula example

```prophet
Public EXP_REC_M(0) As Number
Public EXP_REC_Y(0) As Number

Private Table_Name  As Text
Private Array_Limit As Number
Private Idx         As Number

Array_Limit := SICKMTHS_DIM

If t = 0 Then
  EXP_REC_M(Array_Limit) := 0
Else
  For Idx := 1 To Array_Limit
    If mult(t+11, 12) Then
      If Idx < 10 Then
        Table_Name := "CID_R_M" + NUM_TO_TEXT(Idx, 0)
      Else
        Table_Name := "CID_RM" + NUM_TO_TEXT(Idx, 0)
      EndIf
      EXP_REC_M(Idx) := MORT_RATE(Table_Name, AGE_AT_ENTRY + POLICY_YEAR(t) - 1, -1)
    EndIf
  Next
EndIf

Array_Limit := SICKYRS_DIM

If t = 0 Then
  EXP_REC_Y(Array_Limit) := 0
Else
  For Idx := SICKMTHS_DIM/12 + 1 To Array_Limit
    If mult(t+11, 12) Then
      If Idx < 10 Then
        Table_Name := "CID_R_Y" + NUM_TO_TEXT(Idx, 0)
      Else
        Table_Name := "CID_RY" + NUM_TO_TEXT(Idx, 0)
      EndIf
      EXP_REC_Y(Idx) := MORT_RATE(Table_Name, AGE_AT_ENTRY + POLICY_YEAR(t) - 1, -1)
    EndIf
  Next
EndIf
```

### 6.6  Formula-level option directive

`OPTION` keywords placed at the very start of an extended formula body control
engine-level behaviour.  They must appear before any declarations or code.

```prophet
OPTION FIRST_MODEL_POINT_ONLY
; Body runs only once per run (on the first model point).
; Use for initialisation variables that read files or tables once.
```

### 6.7  Block markers (documentation convention)

`;#blockbegin SectionName` … `;#blockend` are used in well-structured formulas
to delimit logical sections.  They are treated as ordinary comments by the
engine but may be recognised by tooling:

```prophet
;#blockbegin Purpose
; This variable reads the bond data file once on the first model point.
;#blockend

;#blockbegin Initialisation
Public NO_SEGS As Number
;#blockend
```

### 6.8  Early exit — `QUIT`

`QUIT` immediately terminates execution of the extended formula body.  All
`Public` variables retain their last-assigned values.

```prophet
If AG9B_METHOD_MODELED <> ENUM_TO_INT(eAG9B_METHOD.GradedSolvedForInt) Then
  QUIT
EndIf
; code below only runs when GradedSolvedForInt method is selected
```

### 6.9  Line continuation — `_`

A trailing underscore `_` (preceded by whitespace) continues the logical line:

```prophet
pvNongGradeInt := pvNongGradeInt / (1 + intMthlyAg9bPn) * pxEom _
                  + NONG_PAY_PP(tt+1) / (1 + intMthlyAnnivAg9bPn) * pxPmt

CoiSingle(i-1, j) := Min(COI_BY_LIFE.AnnualBaseRates(i-1, j) _
                         * COI_BY_LIFE.MultPc(i-1, j) / 100, _
                         COI_BY_LIFE.AnnualMaxRates(i-1, j), 1)
```

### 6.10  QUITLOOP — break from the innermost loop

`QUITLOOP` immediately exits the innermost `For … Next` or `Do … Loop` block.
Execution continues after the matching `Next` or `Loop`.

```prophet
For Idx_Coupon := 1 To A_BOND_DAT.COUPON_FREQ(Seg)
  CalendarMth := A_BOND_DAT.COUPON_MONTH(Seg, Idx_Coupon)
  If CalendarMth > CALENDAR_MTH(t) Then
    If (CalendarMth - CALENDAR_MTH(t)) < (12 / A_BOND_DAT.COUPON_FREQ(Seg)) Then
      ACCRUED_INT_LOC(Seg) := 1 - (CalendarMth - CALENDAR_MTH(t)) _
                                / (12 / A_BOND_DAT.COUPON_FREQ(Seg))
      QUITLOOP   ; found the right month — stop scanning
    EndIf
  Else
    QUITLOOP
  EndIf
Next
```

### 6.11  Switch statement

Statement form of `Switch` (counterpart of the expression form in 5.12):

```prophet
Switch(Method)
  Case 1:
    Result := BaseValue * Factor1
  Case 2:
    Result := BaseValue * Factor2
  Case Else:
    Result := 0
EndSwitch
```

### 6.12  Multiple lvalue assignment

```prophet
a := b := 0
```

### 6.13  Extended parameter instantiation (`#`)

`#IDENTIFIER(args)` at the start of a formula body is used for
parameterised formula instantiation:

```prophet
#TEMPLATE_NAME(ARG1, ARG2)
```

### 6.14  Do-While loops

Two forms — both terminated by `Loop`:

**Post-condition** (`Do … Loop While`) — body executes at least once:

```prophet
Do
  t_end   := t_start
  t_start := T_INFO(t).T_LASTCALC_ASSETS( T_INFO(t).T_IDX(t_start) )
Loop While t_start > Idx_read_t
```

**Pre-condition** (`Do While … Loop`) — body may not execute at all:

```prophet
Do While DataRead = 0 And I_FUND_ASS.ASSET_BONDS_TAB = 1
  Seg := Seg + 1
  AssetType := READ_GENERIC_TABLE(I_FILE_NAMES.ASSETS_BONDS, "N", Seg, "ASSET_TYPE")
  If AssetType = 0 Or AssetType > 999 Then
    DataRead := 1
    QUITLOOP
  EndIf
  ; ... process segment ...
Loop
```

---

## 7. Key Actuarial Conventions

| Convention | Explanation |
|---|---|
| `t = 0` | Policy inception (or projection start); used for initialisation |
| `DUR_M` | Duration in months at valuation date; `t <= DUR_M` skips pre-projection steps |
| `POL_TERM_M` | Policy term in months; guards against projecting beyond expiry |
| `PROJ_TERM_Y` | Projection term in years; `PROJ_TERM_Y * 12` is the last step |
| `VAR_Y` | Convention: suffix `_Y` usually denotes integer value in years |
| `VAR_M` | Convention: suffix `_M` usually denotes integer value in months |
| `DUR_START` | `> 0` for in-force at valuation start, `<= 0` for new business |
| `mult(t+11, 12)` | True on the last month of each policy year (annual triggers) |
| `Y_VAR` | Convention: prefix `Y_` denotes the annual version of a monthly variable |
| `INTERP(Y_VAR(t), 12)` | Convert annual actuarial functions to monthly projection |
| `isCumulative="1"` | Variable accumulates (sums) across model points in output |
| `isDynCalc="1"` | Recalculated inside each dynamic loop iteration |

---

## 8. Common Idioms

```prophet
-- Near-zero guard
IF ABS(RESERVE(t)) < ZERO_TOL THEN 0 ELSE expr / RESERVE(t)

-- Compound interest: monthly rate from annual
1 - (1 - ANN_RATE(t)) ^ (1/12)

-- Compound interest: annual return from monthly
((1 + M_RATE(t)) ^ 12) - 1

-- Calendar date from entry month and projection step
INT((ENTRY_YEAR * 12 + ENTRY_MONTH + t - 2) / 12)   -- calendar year
MOD(ENTRY_MONTH + t + 10, 12) + 1                   -- calendar month

-- Carry forward until annual recalculation
IF mult(t+11, 12) THEN CALC_ANN_VALUE(t) ELSE HELD_VALUE(t-1)

-- Dynamic loop: act only at the current loop start
IF t = CURR_DYN_ST THEN PROFIT(t) ELSE 0
```

---

## 9. User-Defined Functions (UDFs)

UDFs are declared in a separate library XML file (`<LibraryName>#udf.xml`) and
callable from any formula or extended formula in the same library.

### 9.1  XML structure

UDFs that return a **scalar**:

```xml
<Function>
  <Name>MY_FUNCTION</Name>
  <ReturnType>Number</ReturnType>          <!-- Number | Text | Integer -->
  <Parameters>
    <Parameter><Name>x</Name><Type>Number</Type></Parameter>
    <Parameter><Name>label</Name><Type>Text</Type></Parameter>
  </Parameters>
  <Definition><![CDATA[ ... Return result ]]></Definition>
</Function>
```

UDFs that return an **array** add `<ReturnDimensions>` and `<ReturnDimensionEnumName>`:

```xml
<Function>
  <Name>SIMPLE_LINEAR_REGRESSION_FIT</Name>
  <ReturnType>Number</ReturnType>
  <ReturnDimensions>1</ReturnDimensions>
  <ReturnDimensionEnumName number="0"></ReturnDimensionEnumName>
  <Parameters>
    <Parameter>
      <Name>known_y</Name><Type>Number</Type>
      <Dimensions>1</Dimensions>              <!-- array parameter -->
      <DimensionEnumName number="0"></DimensionEnumName>
    </Parameter>
    <Parameter><Name>no_points</Name><Type>Number</Type></Parameter>
  </Parameters>
  <Definition><![CDATA[
    Local coeffs(0) As Number
    ARRAY_INITIALISE(coeffs, 3)
    ...
    RETURN(coeffs)     <!-- return an array with parentheses -->
  ]]></Definition>
</Function>
```

A product references the UDFs it uses with:

```xml
<UsedUDF name="MY_FUNCTION" />
```
(placed after `<SystemVersion>`, before the first `<ProdVar>`)

### 9.2  UDF body syntax

UDF bodies use the same procedural language as extended formulas with two
differences:

| Feature | Extended formula | UDF body |
|---|---|---|
| Local variable keyword | `Private` | `Local` |
| Return value | n/a (outputs via `Public` vars) | `Return varName` or `RETURN(arrayVar)` |
| Parameters | n/a | Available by name in scope |

`Local` arrays are declared and sized the same way as `Private` and `Public` arrays:

```prophet
Local coeffs(0)   As Number   -- local 1D array (sized by ARRAY_INITIALISE)
Local i           As Integer  -- integer loop counter
ARRAY_INITIALISE(coeffs, 3)
```

`Return varName` returns a scalar; `RETURN(arrayVar)` returns an array (parentheses required).

```prophet
Local OptValCall  As Number
Local expNegRt    As Number

expNegRt := EXP(-r * t1)

If t1 < .001 Then
  OptValCall := MAX(0, sAvg - kCall)
Else
  ; ... compute OptValCall ...
  cNd1 := CUMULATIVE_NORMAL(d1)
  OptValCall := se * cNd1 - xStar * expNegRt * CUMULATIVE_NORMAL(d2)
EndIf

Return OptValCall
```

### 9.3  Calling a UDF

Called like a built-in function:

```prophet
; Standard formula
AG35_MONTH_AVG(b, r, s, t1, eiCredFreq, expBt, sAvg, kCall, volItmCall)

; Extended formula
result := AG35_MONTH_AVG(b, r, s, t1, eiCredFreq, expBt, sAvg, kCall, volItmCall)
```

---

## 10. Module System

A **module** is a reusable product that exposes normal formulae and `Public` extended-formula
outputs for consumption by a parent product or another module.

### 10.1  Marking a product as a module

```xml
<ProductDefinition name="COI_RATES" libraryName="..." isModule="1" ...>
```

### 10.2  Module input variables

Variables whose values are supplied by the parent instead of having their own
formula use a `<ModuleInput>` definition node:

```xml
<!-- Non-time-dependent: one value per model point -->
<ModuleInput isTDep="0" />

<!-- Time-dependent: value re-evaluated at each t -->
<ModuleInput isTDep="1" />
```

The parent product maps its own variables to these inputs when it instantiates
the module.

### 10.3  Accessing module outputs

From a standard formula or extended formula in the parent (or another module),
access a module's `Public` extended-formula outputs with dot notation:

```prophet
COI_BY_LIFE.MaxLives                     -- scalar
COI_CALC_RATES_ANNUAL.Pxy(j)             -- 1D array element
COI_BY_LIFE.AnnualBaseRates(i-1, j)      -- 2D array element
```

The module name is the qualifier prefix.  Module-specific system variables
(`CURR_MODULE_START_T`, `MODULE_NAME`) are listed in Section 4.

### 10.4  Colon syntax for module outputs

The grammar also supports a colon syntax (`:`) for module output access,
used when module linkage needs explicit parameterisation:

```prophet
; Simple: LINK:VAR
MODULE_NAME:OUTPUT_VAR

; With indexes: LINK:VAR(indexes)
MODULE_NAME:OUTPUT_ARRAY(idx)

; With link parameters: LINK(params):VAR(indexes)
MODULE_NAME(param1, param2):OUTPUT_ARRAY(idx)
```
