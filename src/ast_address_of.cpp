#include "ast_address_of.hpp"

namespace ast {

void AddressOf::EmitRISC(std::ostream& stream, Context& context) const {
  if (context.collect_only) {
    return;
  }

  try {
    int offset = context.LookupLocal(identifier_);
    stream << "addi t0, s0, " << offset << std::endl;
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  } catch (...) {
  }

  if (context.IsGlobal(identifier_)) {
    stream << "la t0, " << identifier_ << std::endl;
    context.is_float_expr = false;
    context.is_double_expr = false;
    return;
  }

  throw std::runtime_error("unknown identifier in address-of: " + identifier_);
}

void AddressOf::Print(std::ostream& stream) const {
  stream << "&" << identifier_;
}

}  // namespace ast
