#include <iostream>

#include "ast_context.hpp"

void EmitMainPrologue(std::ostream& out) {
  out << ".globl main\n";
  out << "main:\n";
  out << "  addi sp, sp, -16\n";
  out << "  sw ra, 12(sp)\n";
  out << "  sw s0, 8(sp)\n";
  out << "  addi s0, sp, 16\n";
}

void EmitMainEpilogue(std::ostream& out) {
  out << "  lw ra, 12(sp)\n";
  out << "  lw s0, 8(sp)\n";
  out << "  addi sp, sp, 16\n";
  out << "  ret\n";
}
