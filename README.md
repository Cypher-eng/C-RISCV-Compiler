## 📅 Week 1 Progress Log: Infrastructure & Local Variables

**Development Strategy:** Vertical Slicing. 
Instead of building the entire frontend at once, we focused on completely integrating a single feature end-to-end (from Lexer to RISC-V Assembly) for **local variable declarations and assignments**.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **Project Management Setup & AST Architecture Design** | @PersonA, @PersonB | None | 2 hrs | 2 hrs | ✅ **Done** | **Accurate:** Successfully established the GitHub Projects board and agreed on a vertical-slicing development model centered around the AST. |
| **Lexer Implementation (Flex)** | @PersonA | None | 4 hrs | 3 hrs | ✅ **Done** | **Optimistic:** Finished faster than expected. Proactively implemented regex for advanced tokens (hex, floats), but recorded technical debt for string memory leaks (requires cleanup in parser). |
| **Symbol Table (Context) Development** | @PersonB | None | 5 hrs | 6 hrs | ✅ **Done** | **Pessimistic:** Took longer than expected. Discovered that besides simple variable mapping, we must accurately track the maximum stack frame depth to strictly satisfy the RISC-V ABI 16-byte alignment requirement. |
| **Parser Implementation (Bison)** | @PersonA | Lexer | 6 hrs | 8 hrs | ✅ **Done** | **Pessimistic:** Bison grammar was more complex than anticipated. Initially missed the grammar rules for "variable declarations" and "assignment expressions", requiring secondary patching and refactoring. |
| **AST Node Classes Construction** (e.g., `VariableDecl`) | @PersonA, @PersonB | Parser | 3 hrs | - | 🔄 **In Progress** | Currently encapsulating the parsed outputs into C++ class hierarchies (`ASTNode`) and preparing to expose the `codegen()` virtual interfaces. |
| **RISC-V Assembly Gen for Local Variables** | @PersonB | AST Nodes, Context | 6 hrs | - | ⏳ **Todo** | **Expected Challenge:** Need to tightly integrate AST nodes with the `Context` object to output actual memory read/write instructions (`lw`/`sw`) via stack pointer offsets. |

### 🔍 Week 1 Summary & Adjustments
* **Estimation Analysis:** Our estimates for frontend tokenization were slightly optimistic, but we underestimated the complexity of the C90 grammar rules and the RISC-V memory model.
* **Scope Reduction / Next Steps:** No scope reduction is needed yet. For Week 2, we will allocate more buffer time for debugging Assembly generation (Code Gen) as it proves to be the most error-prone stage.

---

## 📅 Week 2 Progress Log: Arithmetic Expressions & Control Flow

**Development Strategy:** Continued Vertical Slicing. 
Building upon the stable local variable infrastructure, we successfully implemented stack-based arithmetic evaluations and fundamental branch jumping (`if` and `while`) in the RISC-V assembly generation.

| Milestone / Task | Assignee | Dependencies | Planned Effort | Actual Effort | Status | Reflection & Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| **[Update] AST Node Classes Construction** | @PersonA, @PersonB | Parser | 3 hrs | 4 hrs | ✅ **Done** | **Pessimistic:** Required resolving a syntax issue in Bison where variable declarations with initializers (`int x = 5;`) were missing. Successfully mapped Bison's `$2` and `$4` tokens to C++ AST constructors. |
| **[Update] Assembly Gen for Local Variables** | @PersonB | AST Nodes, Context | 6 hrs | 5 hrs | ✅ **Done** | **Optimistic:** The `Context` memory mapping worked perfectly. **Crucial Fix:** Discovered a "two-pass" CodeGen bug where assembly was printed twice (during stack counting and final output). Fixed elegantly by passing a `dummy_stream` during the counting phase. |
| **Arithmetic Expressions (BinaryOp)** | @PersonA, @PersonB | Local Variables | 4 hrs | 5 hrs | ✅ **Done** | **Pessimistic:** Encountered a critical "Register Contract" bug. Left operands were being overwritten by right operands. **Solution:** Implemented hardware stack usage (`addi sp, sp, -4`, `sw t0, 0(sp)`) to protect left operands. Standardized the Application Binary Interface (ABI) so all expressions strictly return their results in the `t0` register. |
| **Basic Control Flow (`If` and `While`)** | @PersonA, @PersonB | AST Nodes | 5 hrs | 4 hrs | ✅ **Done** | **Optimistic:** Utilizing the `NewLabel()` function in the `Context` made branch generation (`beqz`, `j`) surprisingly straightforward. Successfully generated `.L0`, `.L1` labels for accurate jump targets. (Note: `If-Else` branch is pending next implementation). |

### 🔍 Week 2 Summary & Adjustments
* **Estimation Analysis:** Our Week 1 adjustment to allocate more time for CodeGen debugging paid off. The "Register Contract" bug (where `IntConstant` used `a0` but `BinaryOp` expected `t0`) was a major architectural lesson. Standardizing the return register to `t0` completely stabilized our backend.
* **Architecture Validation:** The "dummy stream" strategy for the two-pass AST traversal (to count stack sizes without polluting the output file) proved to be a highly effective and robust design choice.
* **Next Steps:** No scope reduction needed. The core framework is now rock solid. Immediate next steps involve implementing the `Else` branch for `If` statements and extending the logic to handle function arguments/parameters (Week 3 targets).
