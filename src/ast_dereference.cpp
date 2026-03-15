#include "ast_dereference.hpp"

namespace ast {

void Dereference::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  int offset = context.LookupLocal(identifier_);
  stream << "lw t0, " << offset << "(s0)" << std::endl;
  stream << "lw t0, 0(t0)" << std::endl;
  context.is_float_expr = false;
  context.is_double_expr = false;
}

void Dereference::Print(std::ostream& stream) const {
  stream << "*" << identifier_;
}

}  // namespace ast
