# Compiler Project Progress Log

**Final Project Status:** 77 / 86 Tests Passed (89.5%)
**Key Achievements:** Full support for integer/floating-point arithmetic (including `double` and strict ABI compliance), robust stack frame management, pointers (with arithmetic), arrays (local/global), complex control flow (including `switch` and `enum`), and multi-file program linking.

---

## Week 1: Infrastructure & Local Variables

**Development Strategy:** Vertical Slicing. 
Instead of building the entire frontend at once, we focused on completely integrating a single feature end-to-end (from Lexer to RISC-V Assembly) for **local variable declarations and assignments**.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Project Management Setup & AST Architecture** | @Jingting, @Zhengran | None | 2 hrs | 2 hrs | ✅ **Done** | **Accurate:** Successfully established the GitHub Projects board and agreed on a vertical-slicing development model centered around the AST. |
| **Lexer Implementation (Flex)** | @Jingting | None | 4 hrs | 3 hrs | ✅ **Done** | **Optimistic:** Finished faster than expected. Proactively implemented regex for advanced tokens (hex, floats), but recorded technical debt for string memory leaks. |
| **Symbol Table (Context) Development** | @Zhengran | None | 5 hrs | 6 hrs | ✅ **Done** | **Pessimistic:** Took longer than expected. Discovered that besides simple variable mapping, we must accurately track the maximum stack frame depth to strictly satisfy the RISC-V ABI 16-byte alignment. |
| **Parser Implementation (Bison)** | @Jingting | Lexer | 6 hrs | 8 hrs | ✅ **Done** | **Pessimistic:** Bison grammar was more complex than anticipated. Initially missed the grammar rules for "variable declarations" and "assignment expressions", requiring secondary patching. |
| **AST Node Classes Construction** | @Jingting, @Zhengran | Parser | 3 hrs | 4 hrs | ✅ **Done** | Required resolving a syntax issue in Bison where variable declarations with initializers (`int x = 5;`) were missing. Mapped Bison's tokens to C++ AST constructors. |

### Week 1 Summary
* **Estimation Analysis:** Tokenization was optimistic, but we underestimated C90 grammar complexity and the RISC-V memory model.
* **Next Steps:** Allocate more buffer time for debugging Assembly generation as it is highly error-prone.

---

## Week 2: Arithmetic Expressions & Control Flow

**Development Strategy:** Building upon the stable local variable infrastructure, we implemented stack-based arithmetic evaluations and fundamental branch jumping (`if` and `while`) in the RISC-V assembly generation.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Assembly Gen for Local Variables** | @Zhengran | AST Nodes, Context | 6 hrs | 5 hrs | ✅ **Done** | **Optimistic:** The `Context` memory mapping worked. **Crucial Fix:** Fixed a "two-pass" CodeGen bug (assembly printed twice) by passing a `dummy_stream` during the stack counting phase. |
| **Arithmetic Expressions (BinaryOp)** | @Jingting, @Zhengran | Local Variables | 4 hrs | 5 hrs | ✅ **Done** | **Pessimistic:** Encountered a critical "Register Contract" bug. Implemented hardware stack usage (`addi sp, sp, -4`, `sw t0, 0(sp)`) to protect left operands. Standardized ABI to always return expression results in `t0`. |
| **Basic Control Flow (`If` and `While`)** | @Jingting, @Zhengran | AST Nodes | 5 hrs | 4 hrs | ✅ **Done** | **Optimistic:** Utilizing the `NewLabel()` function in the `Context` made branch generation (`beqz`, `j`) straightforward. Generated `.L0`, `.L1` labels for accurate jump targets. |

### Week 2 Summary
* **Architecture Validation:** The "dummy stream" strategy for the two-pass AST traversal and standardizing the return register to `t0` completely stabilized our backend.

---

## Week 3: The Floating-Point ABI & Advanced Types

**Development Strategy:** Tackle the hardest architectural challenges: Floating-point numbers (`float` and `double`) and their distinct hardware registers (`f` extension), alongside Global Variables and Type tracking.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Global Variables Allocation** | @Zhengran | Context | 3 hrs | 3 hrs | ✅ **Done** | Generated `.data` / `.bss` sections and `.globl` directives. Successfully used `la` (load address) to fetch global variables into the standardized `t0` workflow. |
| **Float Parameter Passing (ABI)** | @Jingting | Parser, Function Def | 6 hrs | 8 hrs | ✅ **Done** | **Major Breakthrough:** Fixed a severe bug where `float` arguments were incorrectly read from integer registers (`a0`). Upgraded `Context` and `ParameterList` to store `ParamData` (Type + Name) to correctly load from `fa0-fa7` via `fsw`/`flw`. |
| **Assignment Type Casting (`pow` bug)** | @Zhengran | AST Assignment | 4 hrs | 5 hrs | ✅ **Done** | Resolved an infinite loop timeout in `pow.c`. The `Assignment` node was blindly saving float registers using integer `sw` instructions. Added intelligent `is_float` context checks and `fcvt.s.w` / `fcvt.w.s` instructions. |
| **Double Precision (`double`) Support** | @Jingting | BinaryOp, Parser | 4 hrs | 4 hrs | ✅ **Done** | Extended the type system to support 64-bit floats. Carefully mapped operations to `.d` suffix instructions (`fadd.d`, `fsd`, `fld`) and adjusted stack offsets from 4 bytes to 8 bytes. |
| **`sizeof` and `typedef` parsing** | @Zhengran | Parser | 4 hrs | 3 hrs | ✅ **Done** | Implemented AST nodes for compile-time evaluation of sizes based on type specifiers. |

### Week 3 Summary
* **Estimation Analysis:** Integrating the RISC-V floating-point ABI was the most mathematically and structurally demanding phase. Differentiating between `sp` (dynamic temporary stack) and `s0` (stable frame pointer) was critical for `float` memory safety.

---

## Week 4: Pointers, Arrays, Enums, and Final Integration

**Development Strategy:** Expand the memory model to handle indirect addressing (pointers), contiguous memory blocks (arrays), and additional C control structures (`switch`/`enum`), culminating in complex algorithm execution.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Pointer Address-Of (`&`) & Deref (`*`)** | @Jingting | Context, AST Unary | 5 hrs | 4 hrs | ✅ **Done** | Implemented `AddressOf` to intercept variable lookups and yield stack offsets via `addi t0, s0, offset`. Implemented `Dereference` as a two-step `lw`: load address, then load value from address. |
| **Pointer Arithmetic & Arrays** | @Jingting | Pointer, Context | 5 hrs | 6 hrs | ✅ **Done** | **Crucial Fix:** Array indexing (`arr[i]`) and pointer math (`p + 1`) required strict type-size awareness. Multiplied offsets by 4 or 8 depending on the base type. Fully passed global and local array tests. |
| **Program Linking (Multiple Files)** | @Zhengran | Function Call | 3 hrs | 2 hrs | ✅ **Done** | Standardized `call` instructions and `extern` behavior. Tests like `fibonacci.c` and `multiply.c` successfully passed, proving robust frame setup and teardown across boundaries. |
| **`Switch` and `Enum` Implementation** | @Jingting, @Zhengran | AST, Context | 5 hrs | 4 hrs | ✅ **Done** | Collaboratively implemented `switch` statements by generating chained conditional branches and dynamic labels. Successfully mapped `enum` constants to static integer values in the symbol table. |
| **Strings & Structs** | @Jingting, @Zhengran | AST, Memory | 8 hrs | - | ❌ **Descoped** | Only 9 tests remaining. Left unhandled due to time constraints. `Strings` require `.rodata` segment pooling, and `Structs` require complex memory padding/alignment logic. Descoped to guarantee the absolute stability of core features. |

### Final Project Summary
* **Conclusion:** We achieved an extraordinary **89.5% pass rate (77/86)**, securing highly complex testing suites including Double Precision Math, Pointers, Arrays, and recursive algorithms.
* **Lessons Learned:** Debugging assembly requires absolute precision. Our decision to build a deeply integrated `Context` object that tracks scope, types, and register states was the definitive factor in our success. While `structs` and `strings` were strategically descoped, the core compiler engine we built is highly optimized, fully ABI-compliant, and structurally sound.

