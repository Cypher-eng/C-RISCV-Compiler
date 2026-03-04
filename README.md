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
