# C Compiler Coursework - AI Agent Instructions

## Project Overview
This is a C90-to-RISC-V compiler coursework. The compiler parses pre-processed C90 source code and generates RISC-V assembly. Target environment: Ubuntu 24.04.

## Architecture
- **Lexer**: `src/lexer.flex` (Flex) tokenizes input
- **Parser**: `src/parser.y` (Bison) builds AST from tokens
- **AST**: Hierarchical node classes in `include/` and `src/ast_*.cpp`, each implementing `EmitRISC()` for code generation and `Print()` for debugging
- **Context**: `ast_context.hpp/cpp` manages compilation state (scopes, variables, labels)
- **Main Flow**: `src/compiler.cpp` orchestrates parsing → AST → RISC-V assembly emission

## Build & Test Workflow
- **Build**: `make` (or `cmake --build build`) creates `build/c_compiler`
- **Debug Build**: `make DEBUG=1` adds coverage instrumentation
- **Test**: `./test.py` runs all tests; `./test.py tests/_example` for specific directory
- **Validate Environment**: `./test.py --validate_tests` ensures GCC compatibility
- **Coverage**: `make DEBUG=1`, run tests, then `gcov` on `.gcda` files

## Code Patterns
- **AST Nodes**: Inherit from `ast::Node`, implement `EmitRISC(std::ostream&, Context&)` and `Print(std::ostream&)`
- **Context Usage**: Pass by reference to `EmitRISC`; use for variable allocation, label generation, scope management
- **Memory Management**: Use `NodePtr` (std::unique_ptr<const Node>) for AST ownership
- **Error Handling**: Assume valid input; no need for graceful error recovery
- **RISC-V Generation**: Emit assembly directives and instructions directly to output stream

## Key Files
- `src/compiler.cpp`: Main entry point and compilation pipeline
- `include/ast.hpp`: Includes all AST node headers
- `include/ast_context.hpp`: Context class for compilation state
- `test.py`: Comprehensive test runner with JUnit output
- `docs/c_compiler.md`: Feature requirements and implementation guide

## Conventions
- C++20 with strict warnings and sanitizers (address, leak, undefined)
- `.clang-format` for code formatting
- No optimizations required except optional dead code elimination for bonus marks
- Test inputs are valid C90; focus on correct code generation, not error handling